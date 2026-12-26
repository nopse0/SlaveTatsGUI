#include "node_utils.h"

namespace slavetats_ui{

	RE::BSGeometry* get_overlay_geometry(RE::Actor* actor, bool first_person, const char* node_name) {
		if (!actor) return nullptr;
		auto root = actor->Get3D(first_person);
		if (!root) return nullptr;
		auto obj = root->GetObjectByName(node_name);
		return obj ? obj->AsGeometry() : nullptr;
	}

	bool has_valid_texture_set(RE::BSGeometry* geom) {
		if (!geom) return false;
		auto shaderProp = geom->lightingShaderProp_cast();
		if (!shaderProp || !shaderProp->material) return false;

		auto baseMat = static_cast<RE::BSLightingShaderMaterialBase*>(shaderProp->material);
		return baseMat->textureSet != nullptr;
	}

	void read_geometry_data(RE::BSGeometry* geom, geometry_data& result) {
		if (!geom) return;

		if (auto alphaProp = geom->GetGeometryRuntimeData().alphaProperty.get()) {
			alpha_property a;
			a.blendEnabled = alphaProp->GetAlphaBlending();
			a.testEnabled = alphaProp->GetAlphaTesting();
			a.threshold = alphaProp->alphaThreshold;
			a.alphaFlags = alphaProp->alphaFlags;

			// Optional: Blend-Modes aus alphaFlags entpacken (Bits 1..4 = SrcBlend, Bits 5..8 = DstBlend)
			a.srcBlend = static_cast<RE::NiAlphaProperty::AlphaFunction>((a.alphaFlags >> 1) & 0xF);
			a.dstBlend = static_cast<RE::NiAlphaProperty::AlphaFunction>((a.alphaFlags >> 5) & 0xF);

			result.alpha = std::move(a);
		}

		// 2. BSLightingShaderProperty & EShaderPropertyFlags auslesen
		if (auto shaderProp = geom->lightingShaderProp_cast()) {
			using Flag = RE::BSShaderProperty::EShaderPropertyFlag;

			shader_property_flags f;

			f.rawFlags = shaderProp->flags.underlying();
			f.isDecal = shaderProp->flags.all(Flag::kDecal);
			f.isDynamicDecal = shaderProp->flags.all(Flag::kDynamicDecal);
			f.hasZWrite = shaderProp->flags.all(Flag::kZBufferWrite);
			f.hasZTest = shaderProp->flags.all(Flag::kZBufferTest);
			f.hasEmit = shaderProp->flags.all(Flag::kOwnEmit);
			f.isSkinned = shaderProp->flags.all(Flag::kSkinned);

			result.flags = std::move(f);
		}
	}

	void read_slot_properties(RE::Actor* actor, bool first_person, tattoo_area area, int slot, geometry_data& values) {
		namespace skee = slavetats_ng::skee;
		auto node_name = std::format("{} [ovl{}]", magic_enum::enum_name(area).data(), slot);
		auto geom = get_overlay_geometry(actor, first_person, node_name.c_str());
		if (!geom) return;
		bool can_read_textures = has_valid_texture_set(geom);

		if (skee::override_interface) { // skee only has this since Skyrim 1.6.640, I think
			for (const auto& d : ni_override_definitions) {
				logger::info("Reading key={}, index={}", d.first.key, d.first.index);
				if (d.first.key == 6 || (d.first.key == 9 && !can_read_textures)) {
					values.overrides.emplace(d.first, ni_override_value());
					continue;
				}
				skee::variant result;
				// Very inefficient, I think, doing the same iteration over and over again, should read this directly from the BSGeometry geom
				skee::override_interface->GetNodeProperty(actor, first_person, node_name.c_str(), d.first.key, d.first.index, result);
				// Note: There are no shader properties with type 'Bool', and 'TextureSet' is write only, this isn't saved in the node
				switch (result.GetType()) {
				case skee::variant::Type::Int:
					values.overrides.emplace(d.first, ni_override_value(result.Int()));
					break;
				case skee::variant::Type::Float:
					values.overrides.emplace(d.first, ni_override_value(result.Float()));
					break;
				case skee::variant::Type::String:
					if (auto str = result.String(); str != nullptr) {
						values.overrides.emplace(d.first, ni_override_value(str));
					}
					else {
						values.overrides.emplace(d.first, ni_override_value());
					}
					break;
				default:  // Bool is not used, TextureSet is 'write only', only thing which remains is None (=> std::monostate)
					values.overrides.emplace(d.first, ni_override_value());
				}
			}
		}
		read_geometry_data(geom, values);
	}

	void read_actor_properties(RE::Actor* actor, bool first_person, actor_geometries_t& result) {
		for (auto area : { tattoo_area::BODY, tattoo_area::FACE, tattoo_area::FEET, tattoo_area::HANDS }) {
			for (int slot = 0; slot < get_num_slots(area); slot++) {
				tattoo_key key{ area, slot };
				geometry_data values;
				read_slot_properties(actor, first_person, area, slot, values);
				if (!values.overrides.empty() || values.alpha.has_value() || values.flags.has_value()) {
					result.emplace(key, std::move(values));
				}
			}
		}
	}

	void read_actor_properties_proxy::refresh() {
		actor_geometries_t tmp;
		if (_actor_handle) {
			auto actorPtr = _actor_handle.get();
			if (actorPtr) {
				read_actor_properties(actorPtr.get(), _first_person, tmp);
			}
		}
		{
			std::scoped_lock lock(_mutex);
			_scheduled = false;
			_current = std::move(tmp);
		}
	}

	bool read_actor_properties_proxy::get_value(RE::ActorHandle a_handle, actor_geometries_t& a_result) {
		std::scoped_lock lock(_mutex);
		if (a_handle == _actor_handle) {
			if (!_scheduled) {
				a_result = std::move(_current);
				_scheduled = true;
				SKSE::GetTaskInterface()->AddTask([this]() { this->refresh(); });
				return true;
			}
			else {
				return false;
			}
		}
		else {
			_actor_handle = a_handle;
			a_result.clear();
			if (!_scheduled) {
				_scheduled = true;
				SKSE::GetTaskInterface()->AddTask([this]() { this->refresh(); });
			}
			return true;
		}
	}


}