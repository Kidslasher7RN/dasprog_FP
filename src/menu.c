#include "../include/menu.h"
#include <conio.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/inventory.h"

void clearInput() {
  int cha;

  while ((cha = getchar()) != '\n' && cha != EOF)
    ;
}

int categoriesLen = sizeof(categories) / sizeof(categories[0]);

char pauseMenu() {
  char selected;
  do {
    printf("[Q] Kembali ke Menu Utama\n");
    printf("[K] Keluar dari Aplikasi\n");
    printf("Pilih : ");

    if (scanf(" %c", &selected) != 1)
      return 'K';

    clearInput();
    selected = toupper(selected);
  } while (selected != 'Q' && selected != 'K');

  return selected;
}

char selectMenu() {
  int selected = 0;
  int key;

  const char *menus[] = {"[T] Tambah Data",         "[U] Ubah Data",
                         "[H] Hapus Data",          "[L] Tampilkan Data (All)",
                         "[I] Tampilkan Data (Id)", "[K] Keluar"};

  const char shortcuts[] = {'T', 'U', 'H', 'L', 'I', 'K'};

  while (1) {
    system("cls");

    printf("\n");
    printf("========================================\n");
    printf("             INVENTORY SYSTEM\n");
    printf("========================================\n");

    for (int i = 0; i < 6; i++) {
      if (i == selected)
        printf("> %s\n", menus[i]);
      else
        printf("  %s\n", menus[i]);
    }

    printf("========================================\n");
    printf("Pilih menu (gunakan panah atau ketik huruf) : \n");
    fflush(stdout);

    key = _getch();

    if (key == 0 || key == 224) {
      key = _getch();

      if (key == 72)
        selected = (selected + 5) % 6;

      else if (key == 80)
        selected = (selected + 1) % 6;

      continue;
    }

    if (key == 13)
      return shortcuts[selected];

    key = toupper(key);

    for (int i = 0; i < 6; i++) {
      if (key == shortcuts[i])
        return shortcuts[i];
    }
  }
}

void displayAllItem(const Inventory *inventory) {
  printf("\n");
  printf("================================================================\n");
  printf("                    DAFTAR SELURUH BARANG\n");
  printf("================================================================\n");

  printf(" ID     KATEGORI       NAMA BARANG                  HARGA\n");
  printf("----------------------------------------------------------------\n");

  if (inventory->amount == 0) {
    printf("                  Belum ada barang!\n");
  }

  for (int category = 0; category < 5; category++) {
    for (int i = 0; i < inventory->amount; i++) {
      Item item = inventory->items[i];

      if (item.category == category) {
        printf(" %-6d %-14s %-28.28s Rp %.2f\n", item.id,
               categories[item.category], item.name, item.price);
      }
    }
  }

  printf("================================================================\n");
  printf(" Total Barang: %d\n", inventory->amount);
  printf("================================================================\n");
}

void displayItemById(const Inventory *inventory, int targetId) {

  while (targetId < 0) {
    printf("Masukkan ID yang valid : ");
    scanf("%d", &targetId);
    clearInput();
  }

  int indexTarget = findItemId(inventory, targetId);

  if (indexTarget == -1) {
    printf("ID item %d tidak ditemukan\n", targetId);
    return;
  }

  Item item = inventory->items[indexTarget];

  printf("\n========================================\n");
  printf("             DETAIL BARANG\n");
  printf("========================================\n");
  printf("ID          : %d\n", item.id);
  printf("Nama        : %s\n", item.name);
  printf("Kategori    : %s\n", categories[item.category]);
  printf("Deskripsi   : %s\n", item.description);
  printf("Harga       : Rp %.2f\n", item.price);
  printf("========================================\n");
};

int createItemMenu(Inventory *inventory) {
  if (inventory->amount >= MAX_ITEM) {
    printf("Kapasitas inventory full :(\n");
    return 0;
  }

  Item item;
  int idGenerated = generateId();
  if (!idGenerated) {
    printf("Gagal Menambahkan ID item baru :(\n");
    return 0;
  }
  item.id = idGenerated;

  printf("\n");
  printf("========================================\n");
  printf("           KATEGORI BARANG (Baru)       \n");
  printf("========================================\n");
  printf(" [0] SEMEN\n");
  printf(" [1] CAT\n");
  printf(" [2] KERAMIK\n");
  printf(" [3] SANITASI\n");
  printf(" [4] ELEKTRONIK\n");
  printf("========================================\n");

  int category = -1;
  while (category < 0 || category >= categoriesLen) {
    printf("Masukkan kategori : ");
    scanf("%d", &category);
    clearInput();
  }

  item.category = category;

  do {
    printf("Masukkan nama : ");

    scanf(" %255[^\n]", item.name);

    if (strchr(item.name, ',') != NULL)
      printf("NAMA TIDAK BOLEH MENGANDUNG KOMA!\n");

  } while (strchr(item.name, ',') != NULL);

  do {
    printf("Masukkan deskripsi : ");

    scanf(" %511[^\n]", item.description);

    if (strchr(item.description, ',') != NULL)
      printf("DESKRIPSI TIDAK BOLEH MENGANDUNG KOMA!\n");

  } while (strchr(item.description, ',') != NULL);

  double harga = -1.0;
  while (harga < 0) {
    printf("Masukkan harga : ");
    scanf("%lf", &harga);
    item.price = harga;
    clearInput();
  }

  createItem(inventory, item);
  printf("BARANG BERHASIL DITAMBAHKAN\n");
  return 1;
}

int updateItemMenu(Inventory *inventory) {
  int targetId = -1;

  while (targetId < 0) {
    printf("Masukkan ID yang valid (Update) : ");
    scanf("%d", &targetId);
    clearInput();
  }

  displayItemById(inventory, targetId);

  int indexTarget = findItemId(inventory, targetId);

  if (indexTarget == -1) {
    printf("ID ITEM %d TIDAK DITEMUKAN\n", targetId);
    return 0;
  }

  Item item = inventory->items[indexTarget];

  printf(" [0] SEMEN\n");
  printf(" [1] CAT\n");
  printf(" [2] KERAMIK\n");
  printf(" [3] SANITASI\n");
  printf(" [4] ELEKTRONIK\n");
  printf("========================================");

  int category = -1;
  while (category < 0 || category >= categoriesLen) {
    printf("\nUpdate kategori : ");
    scanf("%d", &category);
    clearInput();
  }
  item.category = category;

  printf("Update nama : ");
  scanf("%255[^\n]", item.name);

  clearInput();

  printf("Update deskripsi : ");
  scanf("%511[^\n]", item.description);

  clearInput();

  double harga = -1.0;
  while (harga < 0) {
    printf("Update harga : ");
    scanf("%lf", &harga);
    item.price = harga;
    clearInput();
  }

  updateItem(inventory, item, indexTarget);
  printf("BARANG (ID %d) BERHASIL DI UPDATE\n", targetId);
  return 1;
};

int deleteItemMenu(Inventory *inventory) {
  int targetId = -1;

  while (targetId < 0) {
    printf("Masukkan ID yang valid (Delete) : ");
    scanf("%d", &targetId);
    clearInput();
  }

  int indexTarget = findItemId(inventory, targetId);

  if (indexTarget == -1) {
    printf("ID ITEM %d TIDAK DITEMUKAN\n", targetId);
    return 0;
  }

  deleteItem(inventory, indexTarget);
  printf("BARANG (ID %d) BERHASIL DIHAPUS\n", targetId);

  return 1;
}