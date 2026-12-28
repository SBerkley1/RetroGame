#include "Inventory.h"
#include <algorithm>

void Inventory::AddItem(ItemType type, int quantity)
{
    auto it = std::find_if(items.begin(), items.end(), [type](const ItemStack& item) {
        return item.type == type;
    });

    if (it != items.end()) {
        it->quantity += quantity;
    } 
    else {
        items.push_back({ type, quantity });
    }
}

bool Inventory::RemoveItem(ItemType type)
{
    auto it = std::find_if(items.begin(), items.end(), [type](const ItemStack& item) {
        return item.type == type;
    });

    if (it == items.end()) {
        return false;
    }

 
    if (it->quantity > 1) {
        it->quantity -= 1;
    }
    else {
        items.erase(it);
    }

    return true;
}

bool Inventory::HasItem(ItemType type) const
{
    auto it = std::find_if(items.begin(), items.end(), [type](const ItemStack& item) {
        return item.type == type;
    });

    if (it == items.end()) {
        return false;
    }

    return true;
}

int Inventory::GetQuantity(ItemType type) const
{
    auto it = std::find_if(items.begin(), items.end(), [type](const ItemStack& item) {
        return item.type == type;
    });

    if (it == items.end()) {
        return 0;
    }

    return it->quantity;
}

const std::vector<ItemStack> &Inventory::GetItems() const
{
    return items;
}
