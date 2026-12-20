#include "../include/menu.h"
#include <stdio.h>

#include "inventory.h"

int selectMenu() {
  int selected;
  scanf("%d", &selected);
  return selected
}

void displayAllItem(Inventory *inventory) {

  printf("\n");
  printf("================================================================\n");
  printf("                    DAFTAR SELURUH BARANG\n");
  printf("================================================================\n");

  printf(" ID     KATEGORI       NAMA BARANG                  HARGA\n");
  printf("----------------------------------------------------------------\n");

  if (inventory->amount == 0) {
    printf("                  Belum ada barang!\n");
  }

  const char *category[] = {"SEMEN", "CAT", "KERAMIK", "SANITASI",
                            "ELEKTRONIK"};

  for (int i = 0; i < inventory->amount; i++) {
    Item item = inventory->items[i];

    printf(" %-6d %-14s %-28s Rp %.2f\n", item.id, category[item.category],
           item.name, item.price);
  }

  printf("================================================================\n");
  printf(" Total Barang: %d\n", inventory->amount);
  printf("================================================================\n");
}

void displayItemById(const Inventory *inventory) {
  int targetId = -1;

  while (targetId < 0) {
    printf("Masukkan ID yang valid :");
    scanf("%d", &targetId);
  }

  int indexTarget = findItemId(&inventory, targetId);

  if (indexTarget == -1) {
    printf("ID item %d tidak ditemukan", targetId);
    return;
  }

  Item item = inventory->items[indexTarget];

  printf("\n========================================\n");
  printf("             DETAIL BARANG\n");
  printf("========================================\n");
  printf("ID          : %d\n", item.id);
  printf("Nama        : %s\n", item.name);
  printf("Kategori    : %s\n", category[item.category]);
  printf("Deskripsi   : %s\n", item.description);
  printf("Harga       : Rp %.2f\n", item.price);
  printf("========================================\n");
};

void createItemMenu(Inventory *inventory) {
  if (inventory.amount >= MAX_ITEM) {
    printf("Kapasitas inventory full :(\n");
    return;
  }

  Item item;
  int idGenerated = generateId();
  if (!idGenerated) {
    printf("Gagal Menambahkan ID item baru :(\n");
    return;
  }
  item.id = idGenerated;

  printf("\n");
  printf("========================================\n");
  printf("           KATEGORI BARANG              \n");
  printf("========================================\n");
  printf(" [0] SEMEN\n");
  printf(" [1] CAT\n");
  printf(" [2] KERAMIK\n");
  printf(" [3] SANITASI\n");
  printf(" [4] ELEKTRONIK\n");
  printf("========================================\n");

  int category = -1;
  while (category < 0) {
    printf("Masukkan kategori: ");
    scanf("%d", &category);
  }

  item.category = category;

  printf("Masukkan nama: ");
  scanf(" %255[^\n]", item.name);

  printf("Masukkan deskripsi: ");
  scanf(" %511[^\n]", item.description);

  printf("Masukkan harga: ");
  scanf("%lf", &item.price);

  createItem(inventory, item);
  printf("Barang berhasil ditambahkan\n");
}

void updateItemMenu(Inventory *inventory) {
  int targetId = -1;

  while (targetId < 0) {
    printf("Masukkan ID yang valid (Update) :");
    scanf("%d", &targetId);
  }

  int indexTarget = findItemId(inventory, targetId);

  if (indexTarget == -1) {
    printf("ID item %d tidak ditemukan", targetId);
    return;
  }

  Item item = inventory->items[indexTarget];

  printf("\n");
  printf("========================================\n");
  printf("           KATEGORI BARANG (Update)     \n");
  printf("========================================\n");
  printf(" [0] SEMEN\n");
  printf(" [1] CAT\n");
  printf(" [2] KERAMIK\n");
  printf(" [3] SANITASI\n");
  printf(" [4] ELEKTRONIK\n");
  printf("========================================\n");

  int category = -1;
  while (category < 0) {
    printf("Update kategori: ");
    scanf("%d", &category);
  }
  item.category = category;

  printf("Update nama: ");
  scanf(" %255[^\n]", item.name);

  printf("Update deskripsi: ");
  scanf(" %511[^\n]", item.description);

  printf("Update harga: ");
  scanf("%lf", &item.price);

  updateItem(inventory, item, indexTarget);
  printf("Barang berhasil di Update\n");
};

void deleteItemMenu(Inventory *inventory) {
   int targetId = -1;

  while (targetId < 0) {
    printf("Masukkan ID yang valid (Delete) :");
    scanf("%d", &targetId);
  }

  int indexTarget = findItemId(inventory, targetId);

  if (indexTarget == -1) {
    printf("ID item %d tidak ditemukan", targetId);
    return;
  }

  deleteItem(inventory, indexTarget);

}