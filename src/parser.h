#ifndef PARSER_H
#define PARSER_H

typedef enum {
  CMD_PROMPT,
  CMD_EXPLAIN,
  CMD_SUMMARIZE,
  CMD_REVIEW,
  CMD_CHAT,
  CMD_HELP,
  CMD_VERSION,
  CMD_INVALID
} CommandType;

typedef struct {
    CommandType command;

    char *prompt;

    char *model;
    char *host;

    int ascii_mode;
    int stdin_mode;
} ParsedCommand;

typedef struct {
  char *flagText;
  CommandType command;
  int isFlag;
} Flag;

ParsedCommand parse_args(int argc, char **argv);
#endif // !PARSER_H
