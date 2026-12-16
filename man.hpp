#ifndef MAN_HPP
#define MAN_HPP

#include <string_view> // std::string_view
#include <optional> // std::optional, std::nullopt

#include <vector> // std::vector

#include "section.hpp" // section_t

#define DIRECTORY_IMPLEMENTATION
#define PATH_IMPLEMENTATION
#define SUFFIX_IMPLEMENTATION
#define ENTRY_IMPLEMENTATION
#define SLICE_IMPLEMENTATION
#define EXCEPTIONS_IMPLEMENTATION
#define EXCEPTION_IMPLEMENTATION
#include "build/Kada/lib/cpp/fayl/directory.hpp" // polutils::fayl::directory_t

namespace man
{
    /**
     * @brief Obtain the path of the page associated with the name and section.
     * @param name Name of the page.
     * @param section Section of the page.
     * @returns The path stored in the cache associated with the given name and section.
     * @retval If the given name or section is not found within the cache, `std::nullopt` is returned.
     */
    std::optional<std::string_view> find(std::string_view name, section_t section);

    /**
     * @brief Fill the global cache based on the given directory.
     * @param directory Directory of manual page files to add to the cache.
     * @returns True if the cache can be filled, else false.
     * @retval If the directory is empty, false is returned.
     * @retval If the extension of the path can not be obtained, false is returned.
     * @retval If the section of the page can not be obtained, false is returned.
     */
    bool fill_cache(const polutils::fayl::directory_t &directory);

    /**
     * @brief Obtain the sections associated the given name.
     * @param name Name to lookup.
     * @returns A vector of sections defined for the given name.
     * @retval If the given name does not exist within the cache, an empty vector is returned.
     */
    std::vector<man::section_t> sections(std::string_view name);

    /**
     * @brief Obtain the size of the global cache.
     * @returns The size of the global cache.
     */
    std::size_t cache_size(void) noexcept;

    /**
     * @brief Obtain a `target` path from the user `environment`.
     * @param name Environment variable name.
     * @returns The target path `root` from the user `environment`.
     * @exception If the environment variable is `not` defined, a `polutils::ValueError` is thrown.
     */
    const char *target(const char *name = "MANPATH");
}

#endif // MAN_HPP

#ifdef MAN_IMPLEMENTATION

#include <cstdio> // std::getenv

#include <string> // std::string
#include <unordered_map> // std::unordered_map

#include <algorithm> // std::transform

namespace
{
    /**
     * @brief Mapping of manual sections to paths.
     */
    using __section_cache_t = std::unordered_map<man::section_t, std::string>;

    /**
     * @brief Mapping of filenames to mappings of manual sections to paths.
     */
    using __cache_t = std::unordered_map<std::string, __section_cache_t>;

    /**
     * @brief Global cache of filenames to mappings of manual sections to paths.
     */
    __cache_t __cache = __cache_t();

    /**
     * @brief The global cache size.
     */
    std::size_t __size;

    /**
     * @brief Determine if the given key is contained within the given cache.
     * @param needle Key to check against the given cache.
     * @param haystack Cache within to check if the given key exists.
     * @returns True if the given key exists within the given haystack, else false.
     */
    bool __key_contains(std::string_view needle, const __cache_t &haystack)
    {
        return haystack.find(needle.data()) != haystack.end();
    }

    /**
     * @brief Determine if the given key is contained within the given cache.
     * @param needle Key to check against the given cache.
     * @param haystack Cache within to check if the given key exists.
     * @returns True if the given key exists within the given haystack, else false.
     */
    bool __section_contains(man::section_t needle, const __section_cache_t &haystack)
    {
        return haystack.find(needle) != haystack.cend();
    }

    /**
     * @brief Insert a given path based on its given section to the the given cache.
     * @param section Section associated with the given path.
     * @param path Path where the page file is stored.
     * @param cache Cache into which to insert the section and path.
     */
    bool __insert(man::section_t section, const polutils::fayl::path_t &path, __cache_t &cache)
    {
        const polutils::fayl::path_t &filename = path.filename();
        std::pair<__cache_t::iterator, bool> cache_pair = cache.try_emplace(filename.to_string(), __section_cache_t{});
        std::pair<__section_cache_t::iterator, bool> section_pair = cache_pair.first->second.try_emplace(section, path.to_string());
        return section_pair.second;
    }

    /**
     * @brief Obtain the first path associated with the given name.
     * @param name Name to lookup in the cache.
     * @returns The first path stored in the cache associated with the given name.
     * @retval If the given name is not found within the cache, `std::nullopt` is returned.
     */
    std::optional<std::string_view> __first(std::string_view name)
    {
        if (!__key_contains(name, __cache)) return std::nullopt;
        return __cache.at(name.data()).cbegin()->second;
    }

    /**
     * @brief Obtain the path associated with the given name and section.
     * @param name Name to lookup in the cache.
     * @param section Section where the name is stored within the cache.
     * @returns The path stored in the cache associated with the given name and section.
     * @retval If the given name or section is not found within the cache, `std::nullopt` is returned.
     */
    std::optional<std::string_view> __section(std::string_view name, man::section_t section)
    {
        if (!__key_contains(name, __cache)) return std::nullopt;
        const __section_cache_t &sections = __cache.at(name.data());
        if (!__section_contains(section, sections)) return std::nullopt;
        return sections.at(section);
    }
}

namespace man
{
    /**
     * @brief Obtain the path of the page associated with the name and section.
     * @param name Name of the page.
     * @param section Section of the page.
     * @returns The path stored in the cache associated with the given name and section.
     * @retval If the given name or section is not found within the cache, `std::nullopt` is returned.
     */
    std::optional<std::string_view> find(std::string_view name, section_t section)
    {
        if (section == section_t::None) return __first(name);
        return __section(name, section);
    }

    /**
     * @brief Fill the global cache based on the given directory.
     * @param directory Directory of manual page files to add to the cache.
     * @returns True if the cache can be filled, else false.
     * @retval If the directory is empty, false is returned.
     * @retval If the extension of the path can not be obtained, false is returned.
     * @retval If the section of the page can not be obtained, false is returned.
     */
    bool fill_cache(const polutils::fayl::directory_t &directory)
    {
        if (directory.is_empty()) return false;
        __cache.reserve(directory.size());
        for (std::size_t index = 0; index < directory.size(); ++index)
        {
            const polutils::fayl::entry_t *entry = directory.at(index);
            if (!entry->is(polutils::fayl::type_t::FILE)) continue;
            const polutils::fayl::path_t &path = entry->path();
            const char *extension = path.extension();
            if (nullptr == extension) return false;
            std::optional<section_t> section = string_to_section(extension);
            if (!section) return false;
            else if (!__insert(section.value(), path, __cache)) return false;
            __size++;
        }
        return true;
    }

    /**
     * @brief Obtain the sections associated the given name.
     * @param name Name to lookup.
     * @returns A vector of sections defined for the given name.
     * @retval If the given name does not exist within the cache, an empty vector is returned.
     */
    std::vector<man::section_t> sections(std::string_view name)
    {
        __cache_t::const_iterator iterator = __cache.find(name.data());
        if (iterator == __cache.cend()) return {};
        const __section_cache_t &section_cache = iterator->second;
        std::vector<man::section_t> result{};
        result.reserve(section_cache.size());
        std::transform(
            section_cache.cbegin(),
            section_cache.cend(),
            std::back_inserter(result),
            [](const auto &section) { return section.first; }
        );
        return result;
    }

    /**
     * @brief Obtain the size of the global cache.
     * @returns The size of the global cache.
     */
    std::size_t cache_size(void) noexcept
    {
        return __size;
    }

    /**
     * @brief Obtain a `target` path from the user `environment`.
     * @param name Environment variable name.
     * @returns The target path `root` from the user `environment`.
     * @exception If the environment variable is `not` defined, a `polutils::ValueError` is thrown.
     */
    const char *target(const char *name)
    {
        const char *variable = std::getenv(name);
        if (nullptr == variable) throw polutils::ValueError("'%s' is not defined in the user environment.", name);
        return variable;
    }
}

#endif // MAN_IMPLEMENTATION