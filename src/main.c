#include "inventory.h"
#include "menu.h"
#include "storage.h"
#include <stdio.h>

int main(void) {
  Inventory inventory = {0};

  if (!loadData(&inventory)) {
    printf("Gagal memuat data :(");
    return 1;
  }

  char choice;

  do {
    choice = selectMenu();

    switch (choice) {
    case 'T':
      if (createItemMenu(&inventory))
        saveData(&inventory);
      break;

    case 'U':
      if (updateItemMenu(&inventory))
        saveData(&inventory);
      break;

    case 'H':
      if (deleteItemMenu(&inventory))
        saveData(&inventory);
      break;

    case 'I':
      displayItemById(&inventory, -1);
      break;

    case 'L':
      displayAllItem(&inventory);
      break;

    case 'K':
      break;

    default:
      printf("Pilihan tidak valid!\n");
      continue;
    }

    if (choice != 'K')
      choice = pauseMenu();

  } while (choice != 'K');

  return 0;
}