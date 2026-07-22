#include <stdio.h>
#include "parser.h"

static const char *BANNER[] = {
    "",
    "          ✦ · ───────────── · ✦",
    "",
    "                ╔═══════╗",
    "                ║ 𝒢𝓁𝓎𝓅𝒽 ║",
    "                ╚═══════╝",
    "",
    "          ✦ · ───────────── · ✦",
    ""
};

// Print parsed command info (used in debugging)
static int printInfo(ParsedCommand cmd) {
  printf("COMMAND: %d\n", cmd.command);
  printf("PROMPT: %s\n", cmd.prompt);
  printf("MODEL: %s\n", cmd.model);
  printf("HOST: %s\n", cmd.host);
  printf("ASCII MODE: %d\n", cmd.ascii_mode);
  printf("STDIN MODE: %d\n", cmd.stdin_mode);
  return 0;
}

static int printBanner() {
  for (size_t i = 0; i < sizeof(BANNER) / sizeof(BANNER[0]); i++) {
      puts(BANNER[i]);
  }
  return 0;
}

int main(int argc, char *argv[]) {
  printBanner();
  ParsedCommand cmd = parseArgs(argc, argv);
  printInfo(cmd);
}
