#ifndef MENU_H
#define MENU_H

#include "inventory.h"

int selectMenu();

void createItemMenu(Inventory *inventory);
void updateItemMenu(Inventory *inventory);
void deleteItemMenu(Inventory *inventory);
void displayItemById(const Inventory *inventory);
void displayAllItem(const Inventory *inventory);

#endif