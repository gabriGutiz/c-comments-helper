#include <stdio.h>
#include <string.h>

#define NOB_UNSTRIP_PREFIX
#define NOB_IMPLEMENTATION
#include "thirdparty/nob.h"

#define FLAG_IMPLEMENTATION
#include "thirdparty/flag.h"

#define file_to_write(f, o) (strlen(*o) != 0 ? o : f)

typedef struct {
    Nob_String_View *items;
    size_t count;
    size_t capacity;
} c_conds;

// Add to nob.h
// Nob_String_View sv_chop_after_delim(Nob_String_View *sv, char c)
// bool sv_chop_all_suffixes(Nob_String_View *sv, Nob_String_View suffix)

void usage(FILE *stream)
{
    const char *program_name = flag_program_name();
    if (program_name == NULL || program_name[0] == '\0') {
        program_name = "clang-comments-adder";
    }

    fprintf(stream, "Usage: %s -f <path> [options]\n\n", program_name);
    fprintf(stream, "Add condition comments to #endif directives in a C/C++ "
                    "source file.\n\n");
    fprintf(stream, "Options:\n");
    flag_print_options(stream);
    fprintf(stream,
            "\nExamples:\n"
            "  %s -f path/to/file.h\n"
            "  %s -f path/to/file.h -i\n",
            program_name, program_name);
}

Nob_String_View sv_chop_after_delim(Nob_String_View *sv, char c)
{
    for (size_t i = 0; i < sv->count; ++i)
        if (sv->data[i] == c) return nob_sv_chop_right(sv, sv->count - i - 1);
    return *sv;
}

bool sv_chop_all_suffixes(Nob_String_View *sv, Nob_String_View suffix)
{
    bool any = false;
    while (nob_sv_ends_with(*sv, suffix)) {
        nob_sv_chop_suffix(sv, suffix);
        any = true;
    }
    return any;
}

int main(int argc, char **argv)
{
    bool *help = flag_bool("help", false, "Prints help to stdout");
    bool *short_help = flag_bool("h", false, "Prints help to stdout");
    bool *inplace = flag_bool(
        "i", false, "Formats the file inplace, rewrites it formatted");
    char **file = flag_str("f", "", "File path to the file to be formatted");
    char **ofile = flag_str("o", "", "Output file path");

    if (!flag_parse(argc, argv)) {
        usage(stderr);
        flag_print_error(stderr);
        exit(1);
    }

    argc = flag_rest_argc();
    argv = flag_rest_argv();
    if (*help || *short_help) {
        usage(stdout);
        exit(0);
    } else if (strlen(*file) == 0) {
        nob_log(NOB_ERROR, "Input file was not provided");
        usage(stderr);
        exit(1);
    } else if (!nob_file_exists(*file)) {
        nob_log(NOB_ERROR, "File %s doesn't exists", *file);
        exit(1);
    } else if (*inplace && strlen(*ofile) != 0) {
        nob_log(NOB_ERROR,
                "Conflicting flags: output file and -i were provided");
        exit(1);
    }

    int result = 0;
    Nob_String_Builder sb = {0};
    if (!nob_read_entire_file(*file, &sb)) {
        nob_log(NOB_ERROR, "Unable to read file %s", *file);
        nob_return_defer(1);
    }

    Nob_String_Builder nsb = {0};
    Nob_String_View sv = nob_sb_to_sv(sb);
    c_conds ifdefs = {0};

    while (sv.count != 0) {
        Nob_String_View line = nob_sv_chop_by_delim(&sv, '\n');
        Nob_String_Builder nl = {0};

        if (nob_sv_starts_with(line, nob_sv_from_cstr("#ifdef")) ||
            nob_sv_starts_with(line, nob_sv_from_cstr("#ifndef")) ||
            nob_sv_starts_with(line, nob_sv_from_cstr("#if"))) {
            nob_da_append(&ifdefs, line);
        } else if (nob_sv_starts_with(line, nob_sv_from_cstr("#endif"))) {
            Nob_String_View def =
                sv_chop_after_delim(&nob_da_pop(&ifdefs), ' ');
            sv_chop_all_suffixes(&def, nob_sv_from_cstr("\\"));
            sv_chop_all_suffixes(&def, nob_sv_from_cstr(" "));
            nob_sb_appendf(&nl, "#endif // " SV_Fmt, SV_Arg(def));
            line = nob_sb_to_sv(nl);
        }

        if (*inplace || strlen(*ofile) != 0) {
            nob_sb_append_sv(&nsb, line);
            nob_sb_appendf(&nsb, "\n");
        } else printf(SV_Fmt "\n", SV_Arg(line));
        nob_sb_free(nl);
    }

    if (inplace || strlen(*ofile) != 0) {
        if (!nob_write_entire_file(*file_to_write(file, ofile), nsb.items,
                                   nsb.count))
            nob_log(NOB_ERROR, "Unable to save file %s",
                    *file_to_write(file, ofile));
    }

defer:
    nob_sb_free(nsb);
    nob_sb_free(sb);
    nob_da_free(ifdefs);

    exit(result);
}
