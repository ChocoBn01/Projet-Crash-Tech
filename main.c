#include "Code/year_data.h"

int main(int argc, char* argv[]) {
  if (argc != 3) {
    printf("Usage: %s <YEAR_DATA|AGE_DATA|CRASH_DATA> <file.csv>\n", argv[0]);
    return 1;
  }
  if (strcmp(argv[1], "YEAR_DATA") == 0) {
    menu_year_data(argv[2]);
  }else if (strcmp(argv[1], "AGE_DATA") == 0) {
        printf("Mode AGE_DATA\n");
  }else{
    printf("Erreur : mode inconnu %s", argv[1]);
    return 1;
  }
  return 0;
}
