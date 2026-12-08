#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NOB_UNSTRIP_PREFIX
#define NOB_IMPLEMENTATION
#include "./thirdparty/nob.h"

#define CFLAGS "-Wall", "-Wextra", "-std=c99", "-D_POSIX_C_SOURCE=200112L"
#define DEBUG_FLAGS "-g", "-O0", "-DDEBUG"
#define VALGRIND_FLAGS "--leak-check=full", "--show-leak-kinds=all", "-s"

#define CFILE "main.c"
#define CC "clang"
#define BIN "./main"
#define TEST_BIN "./tests/test_runner"

#define CLEAR_CMD "rm", "-f", BIN
#define BUILD_CMD CC, CFLAGS, CFILE, "-o", BIN
#define RUN_CMD BIN
#define DEBUG_CMD "gdb", "-tui", BIN
#define VAL_CMD "valgrind", VALGRIND_FLAGS, BIN
#define BUILD_TESTS_CMD CC, CFLAGS, "tests/test_main.c", "-o", TEST_BIN

#define IS(a, b) strcmp(a, b)

int main(int argc, char **argv)
{
    NOB_GO_REBUILD_URSELF(argc, argv);
    size_t cmdc = 0;
    Nob_Cmd *cmdv = NULL;

    if (!(cmdv = malloc(sizeof(Nob_Cmd) * 100)))
        nob_log(NOB_ERROR, "Buy more memory");

    Nob_Cmd build_cmd = {0};
    nob_cmd_append(&build_cmd, BUILD_CMD);

    for (int i = 0; i < argc && argc != 1; ++i) {
        Nob_Cmd cmdn = {0};
        // TODO: think about this logic
        if (IS(argv[i], "run") == 0) {
            nob_cmd_append(&cmdn, RUN_CMD);
            cmdv[cmdc] = cmdn;
            cmdc++;
        } else if (IS(argv[i], "debug") == 0) {
            nob_cmd_append(&build_cmd, DEBUG_FLAGS);
            nob_cmd_append(&cmdn, DEBUG_CMD);
            cmdv[cmdc] = cmdn;
            cmdc++;
        } else if (IS(argv[i], "validate") == 0) {
            nob_cmd_append(&cmdn, VAL_CMD);
            cmdv[cmdc] = cmdn;
            cmdc++;
        } else if (IS(argv[i], "test") == 0) {
            nob_cmd_append(&cmdn, BUILD_TESTS_CMD);
            cmdv[cmdc] = cmdn;
            cmdc++;
            Nob_Cmd cmdt = {0};
            nob_cmd_append(&cmdt, TEST_BIN);
            cmdv[cmdc] = cmdt;
            cmdc++;
        } else continue;
    }

    // Default commands
    Nob_Cmd clear_cmd = {0};
    nob_cmd_append(&clear_cmd, CLEAR_CMD);
    if (!nob_cmd_run(&clear_cmd)) return 1;
    if (!nob_cmd_run(&build_cmd)) return 1;

    for (size_t i = 0; i < cmdc; ++i)
        if (!nob_cmd_run(&cmdv[i])) return 1;

    nob_cmd_free(build_cmd);
    nob_cmd_free(clear_cmd);
    free(cmdv);
    return 0;
}
