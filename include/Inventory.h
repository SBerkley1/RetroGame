#ifndef INVENTORY_CLASS_H
#define INVENTORY_CLASS_H

#include <vector>
#include "ItemStack.h"

class Inventory {
public:
    void AddItem(ItemType type, int quantity = 1);

    bool RemoveItem(ItemType type);

    bool HasItem(ItemType type) const;

    int GetQuantity(ItemType type) const;

    const std::vector<ItemStack>& GetItems() const;

private:
    std::vector<ItemStack> items;
};



#endif // INVENTORY_CLASS_H