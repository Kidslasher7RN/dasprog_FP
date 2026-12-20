#ifndef MENU_H
#define MENU_H

#include "inventory.h"

int selectMenu();

void createItemMenu(Inventory *inventory);
void updateItemMenu(Inventory *inventory);
void displayById(const Inventory *inventory, int id);

#endif