#ifndef MENU_H
#define MENU_H

#include "inventory.h"

char selectMenu();
char pauseMenu();
int createItemMenu(Inventory *inventory);
int updateItemMenu(Inventory *inventory);
int deleteItemMenu(Inventory *inventory);
void displayItemById(const Inventory *inventory, int targetId);
void displayAllItem(const Inventory *inventory);

#endif