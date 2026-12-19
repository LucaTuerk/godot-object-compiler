/**************************************************************************/
/* common.cpp                                                             */
/*                        ___  ___  ___   ___ _____                       */
/*                       / __|/ _ \|   \ / _ \_   _|                      */
/*                      | (_ | (_) | |) | (_) || |                        */
/*                       \___|\___/|___/ \___/ |_|                        */
/*   ___  ___    _ ___ ___ _____    ___ ___  __  __ ___ ___ _    ___ ___  */
/*  / _ \| _ )_ | | __/ __|_   _|  / __/ _ \|  \/  | _ \_ _| |  | __| _ \ */
/* | (_) | _ \ || | _| (__  | |   | (_| (_) | |\/| |  _/| || |__| _||   / */
/*  \___/|___/\__/|___\___| |_|    \___\___/|_|  |_|_| |___|____|___|_|_\ */
/*                                                                        */
/*              This file is part of godot-object-compiler                */
/*                  Copyright (c) 2026 Luca Ian Tuerk                     */
/**************************************************************************/
/*                            MIT LICENCE                                 */
/* Permission is hereby granted, free of charge, to any person obtaining  */
/* a copy of this software and associated documentation files (the        */
/* "Software"), to deal in the Software without restriction, including    */
/* without limitation the rights to use, copy, modify, merge, publish,    */
/* distribute, sublicense, and/or sell copies of the Software, and to     */
/* permit persons to whom the Software is furnished to do so, subject to  */
/* the following conditions:                                              */
/*                                                                        */
/* The above copyright notice and this permission notice shall be         */
/* included in all copies or substantial portions of the Software.        */
/*                                                                        */
/* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,        */
/* EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF     */
/* MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. */
/* IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY   */
/* CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,   */
/* TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE      */
/* SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.                 */
/**************************************************************************/

#include "common.h"

#include "application/application.h"
#include "application/arguments/argument_parsers.h"
#include "library/core/core.h"
#include "library/core/file_system_utilities.h"
#include "library/core/permissions.h"
#include "library/core/string_utilities.h"
#include "test_registry.h"

namespace GodotObjectCompiler
{
    bool generate_files(
        const Path& p_path, String& r_generated_header, String& r_generated_source,
        String& r_register_header, String& r_register_source, ProjectType p_project_type)
    {
        Application application;
        Vector<String> args = TestRegistry::instance()->get_integration_test_application_arguments(
            {"generate", "--generate_flags=regenerate_bindings",
             format("--sources=%s", path_absolute(p_path).c_str())});

        Path test_module_path =
            TestRegistry::instance()->get_godot_root() / "modules" / "test_module";
        if (p_project_type == MODULE) {
            Permissions::instance()->add_write_path(test_module_path);
            create_dir_recursive(test_module_path);

            Path in_module_path = test_module_path / p_path.filename();
            FileWriter writer(in_module_path);
            writer.write(read_file(p_path));

            args = TestRegistry::instance()->get_module_test_application_arguments(
                {"generate", "--generate_flags=regenerate_bindings",
                 format("--sources=%s", path_absolute(in_module_path).c_str())});
        }

        if (application.run(args) != 0) {
            print_err("Failed to generated files.");
            return false;
        }

        if (p_project_type == MODULE) {
            remove_directory(test_module_path);
        }

        const Path base = p_path.parent_path();
        const Path relative = p_project_type == GD_EXTENSION
                                  ? path_relative(p_path, TestRegistry::get_test_root_dir())
                                  : p_path.filename();

        const Path generated_base =
            p_project_type == GD_EXTENSION
                ? path_absolute(TestRegistry::get_generated_path())
                : path_absolute(
                      TestRegistry::get_module_generated_path() / "modules" / "test_module");

        const Path generated_header_path =
            generated_base / Path(string_replace(relative.string(), ".h", ".generated.h"));
        const Path generated_source_path =
            generated_base / Path(string_replace(relative.string(), ".h", ".generated.cpp"));
        const Path register_header_path = generated_base / "generated_register_types.h";
        const Path register_source_path = generated_base / "generated_register_types.cpp";

        if (!filesystem_exists(generated_header_path)) {
            fmt_print_err("Failed to generate header %s", generated_header_path.c_str());
            return false;
        }

        if (!filesystem_exists(generated_source_path)) {
            fmt_print_err("Failed to generate source %s", generated_source_path.c_str());
            return false;
        }

        if (!filesystem_exists(register_header_path)) {
            fmt_print_err(
                "Failed to generate register types header %s", register_header_path.c_str());
            return false;
        }

        if (!filesystem_exists(register_source_path)) {
            fmt_print_err(
                "Failed to generate register types source %s", register_source_path.c_str());
            return false;
        }

        r_generated_header = read_file(generated_header_path);
        r_generated_source = read_file(generated_source_path);
        r_register_header = read_file(register_header_path);
        r_register_source = read_file(register_source_path);
        return true;
    }

    bool property_bound(
        const char* p_property_name, const char* p_variant_type, const String& p_generated_header,
        const String& p_generated_source)
    {
        const String setter_name = format("set_%s", p_property_name);
        const String getter_name = format("get_%s", p_property_name);

        if (!string_contains(p_generated_header, setter_name)) {
            fmt_print_err("Setter definition for \"%s\" not found in header", p_property_name);
            return false;
        }

        if (!string_contains(p_generated_header, getter_name)) {
            fmt_print_err("Getter definition for \"%s\" not found in header", p_property_name);
            return false;
        }

        if (!string_contains(p_generated_source, setter_name)) {
            fmt_print_err("Setter definition for \"%s\" not found in source", p_property_name);
            return false;
        }

        if (!string_contains(p_generated_source, getter_name)) {
            fmt_print_err("Getter definition for \"%s\" not found in source", p_property_name);
            return false;
        }

        if (get_line_that_contains(
                p_generated_source, {"ADD_PROPERTY", p_variant_type, p_property_name})
                .empty()) {
            fmt_print_err(
                "Property binding not found for %s with variant type %s", p_property_name,
                p_variant_type);
            return false;
        }
        return true;
    }

    bool custom_property_bound(
        const char* p_property_name, const char* p_variant_type, const String& p_generated_source)
    {
        if (get_line_that_contains(
                p_generated_source, {"ADD_PROPERTY", p_variant_type, p_property_name})
                .empty()) {
            fmt_print_err(
                "Property binding not found for %s with variant type %s", p_property_name,
                p_variant_type);
            return false;
        }
        return true;
    }

    bool signal_bound(
        const char* p_signal_name, const char* p_variant_type, const String& p_generated_header,
        const String& p_generated_source, bool p_no_args)
    {
        UNUSED(p_generated_header);
        String line = get_line_that_contains(
            p_generated_source, {"ADD_SIGNAL", p_signal_name, p_variant_type});
        if (line.empty()) {
            fmt_print_err("Function bind for \"%s\" not found in source", p_signal_name);
            return false;
        }

        if (p_no_args && string_contains(line, ",")) {
            fmt_print_err(
                "Invalid arguments found for signal bind \"%s\" expecting no args.", p_signal_name);
            return false;
        }
        return true;
    }

    bool function_bound(
        const char* p_function_name, const String& p_generated_header,
        const String& p_generated_source)
    {
        UNUSED(p_generated_header);
        if (get_line_that_contains(p_generated_source, {"bind_method", p_function_name}).empty()) {
            fmt_print_err("Function bind for \"%s\" not found in source", p_function_name);
            return false;
        }
        return true;
    }

    bool virtual_function_bound(
        const char* p_function_name, const char* p_type, const String& p_generated_header,
        const String& p_generated_source)
    {
        String virtual_name = format("_%s", p_function_name);
        String virtual_caller_name = format("%s_virtual_call", p_function_name);

        if (get_line_that_contains(p_generated_source, {"GDVIRTUAL_BIND", virtual_name}).empty()) {
            fmt_print_err("Virtual bind for \"%s\" not found in source", p_function_name);
            return false;
        }

        if (get_line_that_contains(p_generated_source, {virtual_name, "GDVIRTUAL_CALL"}).empty()) {
            fmt_print_err(
                "Virtual call definition for \"%s\" not found in source", p_function_name);
            return false;
        }

        if (get_line_that_contains(p_generated_header, {"GDVIRTUAL", virtual_name, p_type})
                .empty()) {
            fmt_print_err("Virtual definition for \"%s\" not found in header", p_function_name);
            return false;
        }

        if (get_line_that_contains(p_generated_header, {virtual_caller_name}).empty()) {
            fmt_print_err(
                "Virtual caller definition for \"%s\" not found in header", p_function_name);
            return false;
        }

        if (get_line_that_contains(p_generated_source, {virtual_caller_name}).empty()) {
            fmt_print_err(
                "Virtual caller implementation for \"%s\" not found in source", p_function_name);
            return false;
        }

        return true;
    }

    bool class_included(const char* p_class_name, const String& p_generated_source)
    {
        return !get_line_that_contains(
                    p_generated_source, {"#include", pascal_to_snake_case(p_class_name)})
                    .empty();
    }

    String get_line_that_contains(const String& p_content, const Vector<String>& p_search)
    {
        for (const String& line : string_split(p_content, "\n")) {
            bool contains_all = true;
            for (const String& search : p_search) {
                if (!string_contains(line, search)) {
                    contains_all = false;
                }
            }
            if (contains_all) {
                return line;
            }
        }
        return "";
    }

    Size find_line_that_contains(
        const String& p_content, const Vector<String>& p_search, Size p_start_line)
    {
        std::stringstream strstsr(p_content);
        Size i = 0;
        for (String line; std::getline(strstsr, line);) {
            if (p_start_line < i) {
                const bool all_contained =
                    std::all_of(p_search.begin(), p_search.end(), [line](const String& search) {
                        return string_contains(line, search);
                    });
                if (all_contained) {
                    return i;
                }
            }
            ++i;
        }

        return INVALID_SIZE;
    }
    bool enum_bound(
        const char* p_enum_name, bool p_is_flags,
        std::initializer_list<const char*>&& p_check_values, const String& p_generated_source,
        const String& p_generated_header)
    {
        String cast_check_for = p_is_flags ? "VARIANT_BITFIELD_CAST" : "VARIANT_ENUM_CAST";
        String bind_check_for = p_is_flags ? "BIND_BITFIELD_FLAG" : "BIND_ENUM_CONSTANT";

        if (find_line_that_contains(p_generated_header, {cast_check_for, p_enum_name}) ==
            INVALID_SIZE) {
            return false;
        }
        for (const char* value : p_check_values) {
            if (find_line_that_contains(p_generated_source, {bind_check_for, value}) ==
                INVALID_SIZE) {
                return false;
            }
        }
        return true;
    }
} // namespace GodotObjectCompiler
