#ifndef SECTION_HPP_
#define SECTION_HPP_

#include <string_view> // std::string_view
#include <optional> // std::optional

namespace man
{
    /** @brief Representation of a section within the manual. */
    enum class section_t
    {
        None,                    // Describes a catch-all section.
        Header,                  // Describes header files within the POSIX standard.
        Command,                 // Describes user commands.
        PosixCommand,            // Describes user commands within the POSIX standard.
        SystemCall,              // Describes system calls.
        SystemType,              // Describes structures that are used with system calls.
        SystemConstant,          // Describes constants that are used with system calls.
        LibraryCall,             // Describes functions and subroutines within the standard library.
        PosixLibraryCall,        // Describes POSIX-compliant functions and subroutines within the standard library.
        ExtendedLibraryCall,     // Describes specialized, extended, or non-standard library functions.
        LibraryConstant,         // Describes constants, macros, and defined types within the standard library.
        LibraryType,             // Describes structures that are used with standard library.
        LibraryHeader,           // Describes specific header files within the standard library.
        SpecialFiles,            // Describes special files and device drivers.
        FnC,                     // Describes file formats, conventions, and configuration files. Stands for "Formats and Conventions".
        Miscellaneous,           // Describes games, jokes, and amusement programmes.
        AdministrationCommands,  // Describes overviews, conventions, protocols, character sets, and miscellaneous topics.
        KernelRoutines,          // Describes system administration and maintenance commands, typically used by the root user or system administrators.
    };

    /**
     * @brief Obtain a string representation of a given section.
     * @param section Section to represent as a string.
     * @returns A string representation of the given section.
     * @retval If the given section can not be found, `std::nullopt` is returned.
     */
    std::optional<std::string_view> section_to_string(section_t section);

    /**
     * @brief Obtain the section associated with the given section string.
     * @param section String associated with the the section.
     * @returns The section associated with the given section string.
     * @retval If the given section string can not be found, `std::nullopt` is returned.
     */
    std::optional<section_t> string_to_section(std::string_view section);
}

#endif // SECTION_HPP_

#ifdef SECTION_IMPLEMENTATION

#include <string> // std::string
#include <unordered_map> // std::unordered_map

namespace
{
    /**
     * @brief Mapping of strings to sections.
     */
    static const std::unordered_map<std::string_view, man::section_t> __string_section = {
        {"", man::section_t::None},
        {"0", man::section_t::None},
        {"0p", man::section_t::Header},
        {"1", man::section_t::Command},
        {"1p", man::section_t::PosixCommand},
        {"2", man::section_t::SystemCall},
        {"2type", man::section_t::SystemType},
        {"2const", man::section_t::SystemConstant},
        {"3", man::section_t::LibraryCall},
        {"3p", man::section_t::PosixLibraryCall},
        {"3x", man::section_t::ExtendedLibraryCall},
        {"3const", man::section_t::LibraryConstant},
        {"3type", man::section_t::LibraryType},
        {"3head", man::section_t::LibraryHeader},
        {"4", man::section_t::SpecialFiles},
        {"5", man::section_t::FnC},
        {"6", man::section_t::Miscellaneous},
        {"7", man::section_t::AdministrationCommands},
        {"8", man::section_t::KernelRoutines},
    };

    /**
     * @brief Mapping of sections to strings.
     */
    static const std::unordered_map<man::section_t, std::string_view> __section_string = {
        {man::section_t::None, ""},
        {man::section_t::Header, "0p"},
        {man::section_t::Command, "1"},
        {man::section_t::PosixCommand, "1p"},
        {man::section_t::SystemCall, "2"},
        {man::section_t::SystemType, "2type"},
        {man::section_t::SystemConstant, "2const"},
        {man::section_t::LibraryCall, "3"},
        {man::section_t::PosixLibraryCall, "3p"},
        {man::section_t::ExtendedLibraryCall, "3x"},
        {man::section_t::LibraryConstant, "3const"},
        {man::section_t::LibraryType, "3type"},
        {man::section_t::LibraryHeader, "3head"},
        {man::section_t::SpecialFiles, "4"},
        {man::section_t::FnC, "5"},
        {man::section_t::Miscellaneous, "6"},
        {man::section_t::AdministrationCommands, "7"},
        {man::section_t::KernelRoutines, "8"},
    };
}

namespace man
{
    /**
     * @brief Obtain a string representation of a given section.
     * @param section Section to represent as a string.
     * @returns A string representation of the given section.
     * @retval If the given section can not be found, `std::nullopt` is returned.
     */
    std::optional<std::string_view> section_to_string(section_t section)
    {
        std::unordered_map<man::section_t, std::string_view>::const_iterator iterator = __section_string.find(section);
        if (iterator == __section_string.cend()) return std::nullopt;
        return iterator->second;
    }

    /**
     * @brief Obtain the section associated with the given section string.
     * @param section String associated with the the section.
     * @returns The section associated with the given section string.
     * @retval If the given section string can not be found, `std::nullopt` is returned.
     */
    std::optional<section_t> string_to_section(std::string_view section)
    {
        std::unordered_map<std::string_view, man::section_t>::const_iterator iterator = __string_section.find(section);
        if (iterator == __string_section.cend()) return std::nullopt;
        return iterator->second;
    }
}

#endif // SECTION_IMPLEMENTATION