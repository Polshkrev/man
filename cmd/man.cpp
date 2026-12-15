#define MAN_IMPLEMENTATION
#define SECTION_IMPLEMENTATION
#include "../man.hpp"

#define FLAG_IMPLEMENTATION
#include "../build/Kada/lib/c/flag.h"

#define PIPELINE_IMPLEMENTATION
#define PROCESSES_IMPLEMENTATION
#include "../build/Kada/pipeline.h"

/**
 * @brief Mimimum allowed runtime arguments.
 */
#define MINIMUM_ARGUMENTS 1

/**
 * @brief Maximum allowed runtime arguments.
 */
#define MAXIMUM_ARGUMENTS 2

/**
 * @brief Obtain the `man::section_t` from its given runtime argument.
 * @param name Name of the section to lookup.
 * @returns The `man::section_t` from its given runtime argument.
 * @retval If the given name is a `nullptr`, `man::section_t::NONE` is returned.
 */
man::section_t section_flag(const char *name)
{
    if (nullptr == name) return man::section_t::None;
    return man::string_to_section(name).value_or(man::section_t::None);
}

/**
 * @brief Set the string values of the given parameters based on the number of runtime arguments passed to the programme.
 * @param name Result of the name argument.
 * @param section Result of the section argument.
 * @exception If no arguments have been provided to the programme, an `polutils::UnderflowError` is thrown.
 * @exception If the number of arguments provided has exceeded the maximum allowed, an `polutils::OverflowError` is thrown.
 */
void argument_strings(const char **name, const char **section)
{
    std::size_t count = flag_arguments_count();
    switch (count)
    {
        case 0: throw polutils::UnderflowError("No arguments provided.");
        case MINIMUM_ARGUMENTS:
        {
            *name = flag_arguments_at(0);
        } break;
        case MAXIMUM_ARGUMENTS:
        {
            *section = flag_arguments_at(0);
            *name = flag_arguments_at(1);
        } break;
        default: throw polutils::OverflowError("Too many arguments have been provided: minimum=%zu, maximum=%zu", MINIMUM_ARGUMENTS, MAXIMUM_ARGUMENTS);
    }
}

/**
 * @brief Print all available sections for a manual page.
 * @param name Manual page name.
 * @exception If no sections have been defined for the given name, a `polutils::ValueError` is thrown.
 */
void all_sections(const char *name)
{
    std::vector<man::section_t> section_names = man::sections(name);
    if (section_names.empty()) throw polutils::ValueError("No sections defined for '%s'.", name);
    bool first = true;
    for (man::section_t name : section_names)
    {
        std::optional<std::string_view> section_name = man::section_to_string(name);
        if (!section_name) continue;
        else if (!first) std::printf(" ");
        std::printf("%.*s", static_cast<int>(section_name->size()), section_name->data());
        first = false;
    }
    std::printf("\n");
}

/**
 * @brief Append the commands to colourise a manual page.
 * @param pipeline The pipeline to which to append the commands.
 * @param path The path to the manual page.
 * @exception If the pipeline can not be reallocated, an `AllocationError` is printed to standard error and the programme exits.
 */
void colourise(pipeline_t *pipeline, const polutils::fayl::path_t &path, std::string_view root)
{
    std::string filename = path.to_string();
    std::replace(filename.begin(), filename.end(), '\\', '/');
    std::string directories{root};
#ifdef _WIN32
    std::replace(directories.begin(), directories.end(), ';', ':');
#endif // _WIN32
    std::string command = "tbl \"" + filename + "\"";
    pipeline_append(pipeline, command.c_str());
    std::string groff_command = "groff -M \"" + directories + "\" -I \"" + directories + "\" -Z -Tascii -t -e -man";
    pipeline_append(pipeline, groff_command.c_str());
    pipeline_append(pipeline, "grotty -c");
    pipeline_append(pipeline, "less -R -i");
}

int main(int argc, char **argv)
{
    const char *target_variable = man::target();
    const char **target = flag_string("t", target_variable, "Specify the target folder containing the man files.");
    const char **section_search = flag_string("s", nullptr, "Specify the section of the man page to lookup.");
    flag_parse(argc, argv);
    polutils::fayl::directory_t directory{polutils::fayl::path_t{*target} / "man"};
    if (!directory.fill()) throw polutils::IOError("Can not fill directory: %s.", directory.root().to_string());
    else if (!man::fill_cache(directory)) throw polutils::ValueError("Can not fill cache.");
    else if (*section_search)
    {
        all_sections(*section_search);
        return 0;
    }
    const char *name = nullptr;
    const char *section = nullptr;
    argument_strings(&name, &section);
    std::optional<std::string_view> path = man::find(name, section_flag(section));
    if (!path) throw polutils::ValueError("Can not find manual page: '%s'.", name);
    polutils::fayl::path_t file{path.value().data()};
    pipeline_t pipeline = pipeline_init();
    colourise(&pipeline, file, *target);
    if (!pipeline_run(&pipeline))
    {
        pipeline_delete(&pipeline);
        throw polutils::ValueError("Can not run pipeline.");
    }
    pipeline_delete(&pipeline);
    return 0;
}