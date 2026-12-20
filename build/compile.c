#define PROGRAMME_IMPLEMENTATION
#define HEAP_IMPLEMENTATION
#include "Kada/programme.h"

#define FLAG_IMPLEMENTATION
#include "Kada/lib/c/flag.h"

#define FILES_IMPLEMENTATION
#include "Kada/lib/c/fayl/files.h"

#define ENTRY_IMPLEMENTATION
#include "Kada/lib/c/fayl/entry.h"

void add_tags(command_t *command, bool release)
{
    if (!release) return;
    command_append(command, " -O3 -march=native");
}

void add_warnings(command_t *command)
{
    command_append(command, " -Wall -Wextra");
}

void add_standard(command_t *command)
{
    command_append(command, " -std=c++17 -pedantic");
}

void add_debug(command_t *command)
{
    command_append(command, " -ggdb");
}

void build_command(command_t *command, const char *compiler, const char *target_folder, const char *target_name, const char *command_folder, bool release)
{
    command_append(command, compiler);
    if (!release) add_warnings(command);
    add_standard(command);
    if (!release) add_debug(command);
    add_tags(command, release);
    command_appendf(command, " -o %s/%s.exe %s/%s.cpp", target_folder, target_name, command_folder, target_name);
}

int main(int argc, char **argv)
{
    const char **target_name = flag_string("name", "main", "Set the name of the programme to compile.");
    bool *release = flag_bool("release", false, "Compile the programme with release tags.");
    flag_parse(argc, argv);
    const char *compiler = "g++";
    const char *name = "compile";
    const char *command_folder = "cmd";
    const char *target_folder = "bin";
    logger_t *logger = logger_init(name, LOG_DEBUG);
    logger_add_console(logger);
    command_t compile = command_init();
    build_command(&compile, compiler, target_folder, *target_name, command_folder, *release);
    process_t process = command_run_async_logged(&compile, logger);
    if (!process_wait(process))
    {
        size_t checkpoint = buffer_save();
        logger_log(logger, buffer_sprintf("RuntimeError: Can not run command: '%s'.", command_data(&compile)), LOG_CRITICAL);
        if (!process_close(process)) fprintf(stderr,  "ValueError: Can not close the current process.\n");
        logger_delete(&logger);
        command_delete(&compile);
        buffer_rewind(checkpoint);
        return 1;
    }
    if (!process_close(process)) fprintf(stderr,  "ValueError: Can not close the current process.\n");
    logger_delete(&logger);
    command_delete(&compile);
    return 0;
}