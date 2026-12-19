#ifndef INVENTORY_H

#define INVENTORY_H
#define MAX_ITEM 999

typedef enum { SEMEN, CAT, KERAMIK, SANITASI, ELEKTRONIK } Category;

typedef struct {
  Category category;
  char name[256];
  char description[512];
  double price;
} Item;

typedef struct {
  Item items[MAX_ITEM];
  int amount;
} Inventory;

void createItem(Inventory *Inventory);
void readItem(Inventory *Inventory);
void updateItem(Inventory *Inventory);
void deleteItem(Inventory *Inventory);

#endif