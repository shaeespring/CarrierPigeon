/*
 * PIGEONSHRED: todo list shredder
 * Functionality:
 *
 * "pigeonshred (listname)" should destroy the filepath to the todo list
 * which will remove all items inside of the list, as well as removing it from
 * the list of all available lists
 */

#include "birdcage.h"
#include <string.h>

extern int pigeonshred(FILE *output, char *listname) {
  /*
   * pigeonshred (listname)
   * Functionality:
   * -removes an entire list of tasks
   * -prints a congratulatory message
   * -returns an Exit Failure if the list doesn't exist*/
  if (!contains_list(listname)) {
    fprintf(output, "list: %s not available\n", listname);
    return EXIT_FAILURE;
  } else {
    FILE *all = fopen(LISTS_AVAILABLE, "r");
    FILE *new = fopen(strcat(LISTS_DIR, "all_available.txt.new"), "w");
    while (!feof(all)) {
      char *line = read_line(all);
      if (strcmp(line, listname)) {
        fprintf(new, "%s", line);
        fputc('\0', new);
      }
    }
    fclose(all);
    fclose(new);
    remove(LISTS_AVAILABLE);
    char *list =
        malloc(strlen(listname) + strlen(LISTS_DIR) + strlen(".txt") + 1);
    sprintf(list, LISTS_DIR "%s.txt", listname);
    rename(strcat(LISTS_DIR, "all_available.txt.new"), LISTS_AVAILABLE);
    remove(list);
    free(list);
    fprintf(output, "%s completed! Congrats!\n", list);
    return 0;
  }
}

int taskshred(FILE *output, char *listname, char *task) {
  /*
   * pigeonshred (listname) (task)
   * Functionality:
   *  -removes a given task from a given list
   *  -prints a congratulatory message
   *  -returns an Exit Failure if the list doesn't exist*/
  char *list =
      malloc(strlen(listname) + strlen(LISTS_DIR) + strlen(".txt") + 1);
  sprintf(list, LISTS_DIR "%s.txt", listname);
  if (!contains_list(listname)) {
    fprintf(output, "list: %s not available\n", listname);
    return EXIT_FAILURE;
  } else {
    FILE *tasks = fopen(list, "r");
    FILE *new = fopen(strcat(LISTS_DIR, "list.txt.new"), "w");
    while (!feof(tasks)) {
      char *line = read_line(tasks);
      if (strcmp(line, task)) {
        fprintf(new, "%s", line);
        fputc('\0', new);
      }
    }
    fclose(new);
    fclose(tasks);
    rename(strcat(LISTS_DIR, "list.txt.new"), list);
    remove(list);
    free(list);
    fprintf(output, "%s completed! Congrats!\n", task);
    return 0;
  }
}

#ifndef WEBSERVER
int main(int argc, char **argv) {
  int result = 0;
  if (argc < 2) {
    puts("Invalid number of arguments.\nUsage: \n\"shred (listname)\" will "
         "remove the given list");
    return 1;
  } else {
    char *list = argv[1];
    if (argc == 3) {
      char *task = argv[2];
      result = taskshred(stdout, list, task);
    } else {
      result = pigeonshred(stdout, list);
    }
  }
  return result;
}
#endif
