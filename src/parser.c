#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include "parser.h"

const Flag flags[] = {
  { "--help", CMD_HELP, 1 },
  { "--version", CMD_VERSION, 1 },
  { "explain", CMD_EXPLAIN, 0 },
  { NULL, CMD_INVALID, 1 }
};

static Flag getCommandTypeFromFlag(char *arg, int subcommandMode = 0) {
  for (int i = 0; flags[i].flagText != NULL; i++) {
    if (strcmp(flags[i].flagText, arg) == 0) {
      return flags[i];
    }
  }

  return CMD_INVALID;
}

ParsedCommand parse_args(int argc, char **argv) {

  ParsedCommand cmd;

  if (argc == 1) {
    cmd.command = CMD_HELP;
  } else if (argc >= 2) {
    Flag flag = getCommandTypeFromFlag(argv[1]);

    if (flag.command != CMD_INVALID) {
      cmd.command = flagType;
    } else if (argc == 2) {
      cmd.command = CMD_PROMPT;
      cmd.prompt = argv[1];
    }
  }

  return cmd;
}

