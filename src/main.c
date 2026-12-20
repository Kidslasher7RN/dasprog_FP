#include "inventory.h"
#include "menu.h"
#include "storage.h"

int main(void) {
  Inventory inventory = {0};

  if (!loadData(&inventory))
    return 1;

  int choice;

  do {
    choice = selectMenu();

    switch (choice) {
    case 1:
      if (createItemMenu(&inventory))
        saveData(&inventory);
      break;

    case 2:
      if (updateItemMenu(&inventory))
        saveData(&inventory);
      break;

    case 3:
      if (deleteItemMenu(&inventory))
        saveData(&inventory);
      break;

    case 4:
      displayItemById(&inventory);
      break;

    case 5:
      displayAllItem(&inventory);
      break;

    case 6:
      break;
    }

  } while (choice != 6);

  return 0;
}