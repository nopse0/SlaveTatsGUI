#pragma once

#include "nioverride_utils.h"

namespace slavetats_ui {

	struct alpha_property {
		bool     blendEnabled = false;
		bool     testEnabled = false;
		uint8_t  threshold = 0;
		uint16_t alphaFlags = 0;
		RE::NiAlphaProperty::AlphaFunction srcBlend = RE::NiAlphaProperty::AlphaFunction::kOne;
		RE::NiAlphaProperty::AlphaFunction dstBlend = RE::NiAlphaProperty::AlphaFunction::kOne;
	};

	struct shader_property_flags {
		uint64_t rawFlags = 0;
		bool     isDecal = false;
		bool     isDynamicDecal = false;
		bool     hasZWrite = false;
		bool     hasZTest = false;
		bool     hasEmit = false;
		bool     isSkinned = false;
	};

	struct geometry_data {
		// only using the same data structure here, as for NiOverrides, but this here are the shader properties directly, not the NiOverride data (may not be synchronous!)
		ni_override_values overrides; 
		std::optional<shader_property_flags> flags;
		std::optional<alpha_property> alpha;
		bool first_person = false;
	};

	using actor_geometries_t = std::map<tattoo_key, geometry_data>;

	class read_actor_properties_proxy {
		mutable std::recursive_mutex _mutex;
		RE::ActorHandle _actor_handle;
		actor_geometries_t _current;
		bool _first_person;
		bool _scheduled = false;
		void refresh();
	public:
		inline read_actor_properties_proxy(bool first_person) : _first_person(first_person) {}
		bool get_value(RE::ActorHandle a_handle, actor_geometries_t& a_result);
	};

}
