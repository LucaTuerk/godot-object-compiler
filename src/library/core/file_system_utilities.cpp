/**************************************************************************/
/* file_system_utilities.cpp                                              */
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

#include "file_system_utilities.h"

#include <filesystem>

#include "core.h"
#include "library/core/string_utilities.h"
#include "library/library_context.h"
#include "permissions.h"
#include "string_writer.h"

namespace GodotObjectCompiler
{

    String read_file(const Path& p_path)
    {
        const Path absolute = path_absolute(p_path);
        PRINT_VERBOSE("Reading file \"%s\"", absolute.c_str());
        PANIC_COND(
            !filesystem_exists(absolute), "Trying to read non-existing file \"%s\"",
            absolute.c_str());
        std::ifstream ifs;
        ifs.open(absolute.path());
        PANIC_COND(
            !ifs.is_open() || ifs.bad() || ifs.fail(), "Failed to open file \"%s\"",
            absolute.c_str());

        std::ostringstream strstr;
        strstr << ifs.rdbuf();
        return strstr.str();
    }

    void write_file(const Path& p_path, const String& p_content)
    {
        const Path absolute = path_absolute(p_path);
        PRINT_VERBOSE("Writing file \"%s\"", absolute.c_str());
        Permissions::instance()->ensure_is_allowed_write_path(absolute);

        Path base = p_path.parent_path();
        if (!directory_exits(base)) {
            create_dir_recursive(base);
        }

        std::ofstream ofs(absolute.c_str(), std::ios::out | std::ios::binary);
        ofs.write(p_content.c_str(), static_cast<long>(p_content.size()));
    }

    bool filesystem_exists(const Path& p_path)
    {
        if (p_path.empty()) {
            return false;
        }

        const Path absolute = path_absolute(p_path);
        return std::filesystem::exists(absolute.path());
    }

    bool directory_exits(const Path& p_path)
    {
        const Path absolute = path_absolute(p_path);
        return std::filesystem::exists(absolute.path()) &&
               std::filesystem::is_directory(absolute.path());
    }

    bool remove_file(const Path& p_path)
    {
        const Path absolute = path_absolute(p_path);
        PRINT_VERBOSE("Deleting file \"%s\"", absolute.c_str());
        Permissions::instance()->ensure_is_allowed_write_path(absolute);
        if (!is_regular_file(absolute.path())) {
            return false;
        }

        try {
            return std::filesystem::remove(absolute.path());
        } catch (const std::filesystem::filesystem_error& e) {
            UNUSED(e);
            return false;
        }
    }

    bool remove_directory(const Path& p_path)
    {
        const Path absolute = path_absolute(p_path);
        PRINT_VERBOSE("Deleting \"%s\"", absolute.c_str());
        Permissions::instance()->ensure_is_allowed_write_path(absolute);
        if (!is_directory(absolute.path())) {
            return false;
        }

        try {
            return std::filesystem::remove_all(absolute.path()) > 0;
        } catch (const std::filesystem::filesystem_error& e) {
            UNUSED(e);
            return false;
        }
    }

    bool remove_entry(const Path& p_path)
    {
        const Path absolute = path_absolute(p_path);

        if (!filesystem_exists(absolute)) {
            return false;
        }

        if (is_regular_file(absolute.path())) {
            return remove_file(absolute);
        }

        return remove_directory(absolute);
    }

    void write_initial_file_content(const Path& p_path, const String& p_initial_content)
    {
        const Path absolute = path_absolute(p_path);
        if (filesystem_exists(absolute)) {
            return;
        }
        FileWriter writer(absolute);
        writer.write(p_initial_content);
    }

    bool create_dir_recursive(const Path& p_path)
    {
        const Path absolute = path_absolute(p_path);
        PRINT_VERBOSE("Creating directories \"%s\"", absolute.c_str());
        Permissions::instance()->ensure_is_allowed_write_path(absolute);
        return std::filesystem::create_directories(absolute.path());
    }

    Size file_write_time(const Path& p_path)
    {
        const Path absolute = path_absolute(p_path);
        if (!filesystem_exists(absolute)) {
            return 0;
        }

        auto file_time = std::filesystem::last_write_time(absolute.path());
        auto sctp = std::chrono::time_point_cast<std::chrono::system_clock::duration>(
            file_time - std::filesystem::file_time_type::clock::now() +
            std::chrono::system_clock::now());
        return std::chrono::system_clock::to_time_t(sctp);
    }

    Path path_relative(const Path& p_path, const Path& p_base)
    {
        const bool path_is_res = string_prefix(p_path.string(), "res:");
        const bool base_is_res = string_prefix(p_base.string(), "res:");
        if (path_is_res != base_is_res) {
            PANIC(
                "Invalid argument. Trying to get relative path but one path is a resource path while the other is a regular path. (\"%s\", \"%s\")",
                p_path.c_str(), p_base.c_str());
        }

        if (path_is_res && base_is_res) {
            return path_relative(
                Path(p_path.string().substr(
                    std::min(p_path.string().size(), static_cast<size_t>(5)))),
                Path(p_base.string().substr(
                    std::min(p_base.string().size(), static_cast<size_t>(5)))));
        }

        return Path(std::filesystem::relative(p_path.path(), p_base.path()));
    }

    Path path_absolute(const Path& p_path)
    {
        if (p_path.empty() || p_path.string() == ".") {
            return path_cwd();
        }
        return Path(std::filesystem::absolute(p_path.path()));
    }

    String path_vector_combine(const Vector<Path>& p_paths, const String& p_delimiter)
    {
        StreamWriter writer;
        for (Size i = 0; i < p_paths.size(); i++) {
            if (i != 0) {
                writer.write(p_delimiter);
            }
            writer.write(p_paths.at(i).string());
        }
        return writer.get_string();
    }

    Vector<Path> path_vector_split(const String& p_paths, const String& p_delimiter)
    {
        Vector<String> split = string_split(p_paths, p_delimiter);
        Vector<Path> result;

        for (const String& path : split) {
            result.emplace_back(path);
        }
        return result;
    }

    Path path_cwd()
    {
        return Path(std::filesystem::current_path());
    }

    Vector<Path> directory_files(const Path& p_path)
    {
        const Path absolute = path_absolute(p_path);
        PANIC_COND(
            !directory_exits(absolute), "Trying to iterate non existing directory \"%s\"",
            absolute.c_str());

        Vector<Path> result;
        std::filesystem::directory_iterator iter(absolute.path());
        for (const auto& entry : iter) {
            if (entry.is_regular_file()) {
                result.emplace_back(entry.path());
            }
        }

        return result;
    }

    Vector<Path> directory_files_recursive(const Path& p_path)
    {
        const Path absolute = path_absolute(p_path);

        if (!directory_exits(absolute)) {
            PRINT_ERROR("Trying to iterate non existing directory \"%s\"", absolute.c_str());
            return {};
        }

        Vector<Path> result;
        std::filesystem::recursive_directory_iterator iter(absolute.path());
        for (const auto& entry : iter) {
            if (entry.is_regular_file()) {
                result.emplace_back(entry.path());
            }
        }

        return result;
    }

    Vector<Path> directory_entries(const Path& p_path)
    {
        const Path absolute = path_absolute(p_path);
        PANIC_COND(
            !directory_exits(absolute), "Trying to iterate non existing directory \"%s\"",
            absolute.c_str());

        Vector<Path> result;
        std::filesystem::directory_iterator iter(absolute.path());
        for (const auto& entry : iter) {
            if (entry.is_regular_file() || entry.is_directory()) {
                result.emplace_back(entry.path());
            }
        }
        return result;
    }

    bool directory_empty(const Path& p_path)
    {
        return directory_entries(p_path).size() == 0;
    }

    bool path_is_descendant(const Path& p_possible_ancestor, const Path& p_possible_child)
    {
        const auto ancestor = path_absolute(p_possible_ancestor).path();
        const auto child = path_absolute(p_possible_child).path();

        if (ancestor.empty() || std::distance(ancestor.begin(), ancestor.end()) >
                                    std::distance(child.begin(), child.end())) {
            return false;
        }

        const auto mismatch = std::mismatch(ancestor.begin(), ancestor.end(), child.begin()).first;
        return mismatch == ancestor.end();
    }

    bool could_be_path(const Path& p_path)
    {
        return could_be_dir_path(p_path) || could_be_file_path(p_path);
    }

    bool could_be_dir_path(const Path& p_path)
    {
        // TODO
        return !p_path.empty();
    }

    bool could_be_file_path(const Path& p_path)
    {
        // TODO
        return !p_path.empty();
    }

    String header_path(const Path& p_include_path, const Path& p_file_path)
    {
        const Path include_absolute = path_absolute(p_include_path);
        const Path file_absolute = path_absolute(p_file_path);
        const Path relative = path_relative(file_absolute, include_absolute);
        return string_replace(relative.string(), "\\", "/");
    }

} // namespace GodotObjectCompiler
