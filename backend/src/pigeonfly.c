/*
PIGEONFLY: Writes todo items to lists

FUNCTIONALITY:
"pigeonfly (listname) -m (message)" to write to a file containing a to
do list. Entering a valid message should prompt user to add an optional due date
*/

#include "birdcage.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

extern int appendTask(char *message, char *listname) {
  /*
   * pigeonfly (listname) -m (message)
   * FUNCTIONALITY:
   * -adds a given task to a given list
   * -will not add the list to the list of all lists if the list already exists
   *
   * */
  FILE *ptrlists = fopen(LISTS_AVAILABLE, "a+");

  if (ptrlists == NULL) {
    printf("Failed to open file: %s", LISTS_AVAILABLE);
    return EXIT_FAILURE;
  }

  char *list =
      malloc(strlen(listname) + strlen(LISTS_DIR) + strlen(".txt") + 1);
  sprintf(list, LISTS_DIR "%s.txt", listname);
  FILE *fileptr = fopen(list, "a");

  if (fileptr == NULL) {
    perror("fopen() failed");
    return EXIT_FAILURE;
  }
  fprintf(fileptr, "%s", message);
  fputc('\0', fileptr);
  if (!contains_list(listname)) {
    fprintf(ptrlists, "%s", listname);
    fputc('\0', ptrlists);
  }
  fclose(ptrlists);
  fclose(fileptr);
  return 0;
}

#ifndef WEBSERVER
int main(int argc, char **argv) {
  int result = 0;
  if (argc < 3) {
    puts("Invalid number of arguments.\nUsage: pigeonfly (listname) -m (item)");
    return 1;
  }
  char *command = argv[2];
  char *listname = argv[1];

  if (!strcmp(command, "-m")) {
    if (argc < 4) {
      puts("Invalid number of arguments.\nUsage: pigeonfly (listname) -m (item)");
      return 1;
    }
    char *message = argv[3];
    result = appendTask(message, listname);
  }
  else {
    puts("Unknown command.\nUsage: pigeonfly (listname) -m (item)");
    return 1;
  }

  return result;
}
#endif
