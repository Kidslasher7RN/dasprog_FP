#include "../include/inventory.h"
#include <stdio.h>

const char *const categories[] = {"SEMEN", "CAT", "KERAMIK", "SANITASI",
                                  "ELEKTRONIK"};

int generateId() {

  FILE *file = fopen("./data/auto_increment.txt", "r");
  int id;

  if (file == NULL)
    return 0;

  fscanf(file, "%d", &id);
  fclose(file);

  file = fopen("./data/auto_increment.txt", "w");

  if (file == NULL)
    return 0;

  fprintf(file, "%d", id + 1);
  fclose(file);

  return id;
}

int findItemId(const Inventory *inventory, int target) {
  int left = 0;
  int right = inventory->amount - 1;
  int mid;

  while (left <= right) {
    mid = (left + right) / 2;

    if (inventory->items[mid].id == target)
      return mid;

    if (target > inventory->items[mid].id)
      left = mid + 1;
    else
      right = mid - 1;
  }

  return -1;
}

void createItem(Inventory *inventory, Item item) {
  inventory->items[inventory->amount] = item;
  inventory->amount++;
}
void updateItem(Inventory *inventory, Item item, int target) {
  inventory->items[target] = item;
};

void deleteItem(Inventory *inventory, int indexTarget) {
  for (int i = indexTarget; i < inventory->amount - 1; i++) {
    inventory->items[i] = inventory->items[i + 1];
  }

  inventory->amount--;
};
