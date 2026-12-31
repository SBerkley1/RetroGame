#ifndef ITEM_CLASS_H
#define ITEM_CLASS_H

enum class ItemType {
    key,
    potion,
    bomb,
    weapon,
    armor,
    frog
};

class Item {
public:
    Item(ItemType type);

    ItemType GetType() const;

private:
    ItemType type;
};



#endif // ITEM_CLASS_H