#ifndef INVENTORY_H

#define INVENTORY_H
#define MAX_ITEM 999

typedef enum { SEMEN, CAT, KERAMIK, SANITASI, ELEKTRONIK } Category;

typedef struct {
  int id;
  Category category;
  char name[256];
  char description[512];
  double price;
} Item;

typedef struct {
  Item items[MAX_ITEM];
  int amount;
} Inventory;

void createItem(Inventory *inventory, Item item);
void readItem(Inventory *inventory);
void updateItem(Inventory *inventory, Item item, int target);
void deleteItem(Inventory *inventory);
int generateId();
int findItemId(const Inventory *inventory, int target);

#endif