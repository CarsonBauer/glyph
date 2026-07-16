#include <stdio.h>
#include "parser.h"

int main(int argc, char *argv[]) {
  ParsedCommand cmd = parse_args(argc, argv);
  printf("%d", cmd.command);
}
