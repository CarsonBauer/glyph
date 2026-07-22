#ifndef PARSER_H
#define PARSER_H

typedef enum
{
  STATE_NORMAL,
  STATE_EXPECT_MODEL,
  STATE_EXPECT_HOST,
  STATE_EXPECT_PORT,
  STATE_EXPECT_PROMPT,
  STATE_EXPECT_SINGLE_ARG,
  STATE_EXPECT_ASCII,
  STATE_EXIT
} ParserState;

typedef enum {
  CMD_PROMPT,
  CMD_EXPLAIN,
  CMD_SUMMARIZE,
  CMD_REVIEW,
  CMD_CHAT,
  CMD_HELP,
  CMD_VERSION,
  CMD_INVALID,
  CMD_ASCII
} CommandType;

typedef enum {
  FLG_MODEL,
  FLG_ASCII,
  FLG_HOST,
  FLG_PORT,
  FLG_INVALID
} FlagType;

typedef struct {
    CommandType command;

    char *prompt;

    char *model;
    char *host;

    int ascii_mode;
    int stdin_mode;
} ParsedCommand;

typedef int (*parserFunc)(ParsedCommand*, int, char**, int*, CommandType);

typedef struct {
  char *cmdText;
  CommandType commandType;
  ParserState state;
} CommandEntry;

typedef struct {
  char *flagText;
  FlagType flagType;
  ParserState state;
} FlagEntry;

ParsedCommand parseArgs(int argc, char **argv);
#endif // !PARSER_H
