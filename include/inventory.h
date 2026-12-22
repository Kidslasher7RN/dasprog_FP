#ifndef INVENTORY_H

#define INVENTORY_H
#define MAX_ITEM 1000

typedef enum {
  UNREGISTERED = -1,
  SEMEN = 0,
  CAT,
  KERAMIK,
  SANITASI,
  ELEKTRONIK
} Category;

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

extern const char *const categories[5];

void createItem(Inventory *inventory, Item item);
void updateItem(Inventory *inventory, Item item, int target);
void deleteItem(Inventory *inventory, int targetId);
int generateId();
int findItemId(const Inventory *inventory, int target);

#endif