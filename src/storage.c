#include <stdio.h>
#include <string.h>

#include "../include/inventory.h"
#include "../include/storage.h"

Category getCategory(const char *category) {
  for (int i = 0; i < 5; i++) {
    if (strcmp(category, categories[i]) == 0)
      return (Category)i;
  }

  return UNREGISTERED;
}

int loadData(Inventory *inventory) {
  FILE *fileRead = fopen("./data/data.txt", "r");

  if (fileRead == NULL) {
    printf("Error saat membuka file :(\n");
    return 0;
  }

  inventory->amount = 0;

  char line[1024];

  while (inventory->amount < MAX_ITEM &&
         fgets(line, sizeof(line), fileRead) != NULL) {

    Item item;
    char category[16];

    int result = sscanf(line, "%d,%15[^,],%255[^,],%511[^,],%lf", &item.id,
                        category, item.name, item.description, &item.price);

    if (result != 5)
      continue;

    item.category = getCategory(category);

    if (item.category == UNREGISTERED)
      continue;

    inventory->items[inventory->amount] = item;
    inventory->amount++;
  }

  fclose(fileRead);
  return 1;
};

int saveData(const Inventory *inventory) {
  FILE *fileWrite = fopen("./data/data.txt", "w");

  if (fileWrite == NULL) {
    printf("Error saat membuka file :(\n");
    return 0;
  }

  for (int i = 0; i < inventory->amount; i++) {
    Item item = inventory->items[i];

    int result = fprintf(fileWrite, "%d,%s,%s,%s,%.2f\n", item.id,
                         categories[item.category], item.name, item.description,
                         item.price);

    if (result < 0) {
      fclose(fileWrite);
      printf("Error saat menyimpan data :(\n");
      return 0;
    }
  }

  if (fclose(fileWrite) == EOF) {
    printf("Error saat menyelesaikan penyimpanan data :(\n");
    return 0;
  }

  return 1;
}