#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include "parser.h"

const CommandEntry commandDict[] = {
  { "--help", CMD_HELP, STATE_NORMAL },
  { "--version", CMD_VERSION, STATE_NORMAL },
  { "explain", CMD_EXPLAIN, STATE_EXPECT_PROMPT },
  { "review", CMD_REVIEW, STATE_NORMAL },
  { "chat", CMD_CHAT, STATE_NORMAL },
  { "summarize", CMD_SUMMARIZE, STATE_EXPECT_SINGLE_ARG },
  { "ascii", CMD_ASCII, STATE_EXPECT_PROMPT },
  { NULL, CMD_INVALID, STATE_NORMAL }
};

const FlagEntry flagDict[] = {
  { "--model", FLG_MODEL, STATE_EXPECT_MODEL },
  { "--ascii", FLG_ASCII, STATE_NORMAL },
  { "--host", FLG_HOST, STATE_EXPECT_HOST },
  { "--port", FLG_PORT, STATE_EXPECT_PORT },
  { NULL, FLG_INVALID, STATE_NORMAL }
};


static CommandEntry commandLookup(char *arg) {
  int i;
  for (i = 0; commandDict[i].cmdText != NULL; i++) {
    if (strcmp(commandDict[i].cmdText, arg) == 0) {
      return commandDict[i];
    }
  }

  return commandDict[i];
}

static FlagEntry flagLookup(char *arg) {
  int i;
  for (i = 0; flagDict[i].flagText != NULL; i++) {
    if (strcmp(flagDict[i].flagText, arg) == 0) {
      return flagDict[i];
    }
  }

  return flagDict[i];
}

static int mutateParsedCommand(ParsedCommand *parsedCommand, ParserState *state, int argc, char **argv, int index) {
  switch (*state) {
    case STATE_EXPECT_MODEL:
      parsedCommand->model = argv[index];
      break;
    case STATE_EXPECT_SINGLE_ARG:
      parsedCommand->prompt = argv[index];
      break;
    case STATE_EXPECT_HOST:
      parsedCommand->host = argv[index];
      break;
    case STATE_EXPECT_PROMPT:
      if (index == argc) {
        parsedCommand->prompt = argv[index];
      } else {
        char *prompt = malloc(1);
        prompt[0] = '\0';
        for (int i = index; i < argc; i++) {
          size_t newSize = strlen(prompt) + strlen(argv[i]) + 2;
          char *tmp = realloc(prompt, newSize);

          if (tmp == NULL) {
            free(prompt);
            return 1;
          }

          prompt = tmp;

          strcat(prompt, argv[i]);
          if (i < argc - 1) {
            strcat(prompt, " ");
          }
        }
        parsedCommand->prompt = prompt;
      }
      *state = STATE_EXIT;
      break;
    default:
      break;
  }
  *state = STATE_NORMAL;
  return 0;
}

ParsedCommand parseArgs(int argc, char **argv) {

  ParsedCommand parsedCommand = {
    .command = CMD_INVALID,
    .prompt = NULL,
    .model = NULL,
    .host = NULL,
    .ascii_mode = 0,
    .stdin_mode = !isatty(STDIN_FILENO)
  };

  if (argc == 1) {
    parsedCommand.command = CMD_HELP;
  } else {
    ParserState state = STATE_NORMAL;
    for (int i = 1; i < argc; i++) {
      if (state == STATE_NORMAL) {
        FlagEntry flag = flagLookup(argv[i]);
        if (flag.flagType != FLG_INVALID) {
          state = flag.state;
          if (flag.flagType == FLG_ASCII) {
            parsedCommand.ascii_mode = 1;
          }
        } else {
          CommandEntry cmd = commandLookup(argv[i]);
          if (cmd.commandType != CMD_INVALID) {
            parsedCommand.command = cmd.commandType;
            state = cmd.state;
          } else {
            parsedCommand.command = CMD_PROMPT;
            state = STATE_EXPECT_PROMPT;
          }
        }
      } else if (state == STATE_EXIT) {
        break;
      } else {
        state = mutateParsedCommand(&parsedCommand, &state, argc, argv, i);
      }
    }
  }

  return parsedCommand;
}
