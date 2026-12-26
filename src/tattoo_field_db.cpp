#include "tattoo_field_db.h"
//#include <nlohmann/json.hpp>
#include <glaze/glaze.hpp>

template <>
struct glz::meta<slavetats_ui::jvalue_type> {
    using enum slavetats_ui::jvalue_type;
    static constexpr auto value = enumerate(
        "j_no_value", j_no_value,
        "j_none", j_none,
        "j_int", j_int,
        "j_float", j_float,
        "j_complex", j_complex,
        "j_form", j_form,
        "j_string", j_string
    );
};

template <>
struct glz::meta<slavetats_ui::field_db::value_range> {
    using enum slavetats_ui::field_db::value_range;
    static constexpr auto value = enumerate(
        "unconstrained", unconstrained,
        "rgb", rgb,
        "boolean", boolean,
        "between_0_and_1", between_0_and_1,
        "texture_name", texture_name
    );
};

// Must be in global namespace
template <>
struct glz::meta<slavetats_ui::field_db::field_definition> {
    using T = slavetats_ui::field_db::field_definition;
    static constexpr auto value = object(
        "name", &T::name,
        "type", &T::type,
        "range", &T::range,
        "editable", &T::editable
    );
};

namespace slavetats_ui {

    namespace field_db {

        field_db_t field_db;
    
        void load_field_db() {
            logger::info("in load_field_db");
            spdlog::default_logger()->flush();

            const std::string path = "data/skse/plugins/SlaveTatsNG/tattoo_field_db.json";
            std::ifstream file(path, std::ios::binary);
            if (!file) {
                logger::fatal("Failed to open {}", path);
                spdlog::default_logger()->flush();
            }

            std::string buffer((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
            logger::info("read {} bytes", buffer.size());
            spdlog::default_logger()->flush();

            constexpr glz::opts options{
                .comments = true,
                .error_on_unknown_keys = false
            };

            // Had a crash here with the automatic glaze reflection code, field_definition struct only works with explicit meta data
            if (auto ec = glz::read<options>(field_db, buffer); ec) {
                logger::fatal("Failed to parse {}: {}", path, glz::format_error(ec, buffer));
            }

            logger::info("field_db loaded ({} entries)", field_db.size());
            spdlog::default_logger()->flush();
        }
    
    
    
    }




}
