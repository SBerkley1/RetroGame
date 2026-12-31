#include "InventoryUI.h"

void InventoryUI::Draw(const Player &player, int screenWidth, int screenHeight) const
{
    const int SLOT_COUNT = 5;

    const int panelWidth = 500;
    const int panelHeight = 350;

    const int panelX = (screenWidth - panelWidth) / 2;
    const int panelY = (screenHeight - panelHeight) / 2;

    DrawRectangle(panelX, panelY, panelWidth, panelHeight, DARKBLUE);
    DrawRectangleLines(panelX, panelY, panelWidth, panelHeight, GOLD);

    DrawText("INVENTORY", panelX + 20, panelY + 20, 24, GOLD);  // (string, x, y, fontSize, color)

    const int slotSize = 60;
    const int slotSpacing = 20;
    const int totalWidth = (slotSize * SLOT_COUNT) + (slotSpacing * (SLOT_COUNT -1));

    const int startX = panelX + (panelWidth - totalWidth) / 2;
    const int slotY = panelY + 100;

    // counts for items
    int keyCount = player.GetQuantity(ItemType::key);
    int potionCount = player.GetQuantity(ItemType::potion);
    int frogCount = player.GetQuantity(ItemType::frog);

    // will need to replace 5 with a variable later
    for (int i = 0; i < SLOT_COUNT; ++i) {
        int slotX = startX + i * (slotSize + slotSpacing);

        DrawRectangle(slotX, slotY, slotSize, slotSize, DARKGRAY);
        DrawRectangleLines(slotX, slotY, slotSize, slotSize, GOLD);

        // ItemType::key ////////////////////////////////
        if (i == 0 && keyCount > 0) {
            // draw key with a circle and rectangle
            DrawCircle(
                slotX + 20,
                slotY + 25,
                8,
                GOLD
            );
            DrawRectangle(
                slotX + 27,
                slotY + 23,
                20,
                4,
                GOLD
            );

            // show the quantity of item below item box
            DrawText(
                TextFormat("x%d", keyCount),
                slotX + 5,
                slotY + slotSize + 5,
                20,
                GOLD
            );
        }

        // ItemType::potion ////////////////////////////////
        if (i == 1 && potionCount > 0) {
            // draw potion bottle
            DrawRectangle(
                slotX + 20,
                slotY + 20,
                20,
                28,
                PURPLE
            );

            DrawRectangle(
                slotX + 24,
                slotY + 12,
                12,
                8,
                GRAY
            );

            // show the quantity of item below item box
            DrawText(
                TextFormat("x%d", potionCount),
                slotX + 5,
                slotY + slotSize + 5,
                20,
                GOLD
            );
        }

        // ItemType::frog ////////////////////////////////////
        if (i == 2 && frogCount > 0) {
            // frog body
            DrawRectangle(
                slotX + 15,
                slotY + 25,
                30,
                18,
                GREEN
            );

            // frog eyes
            DrawCircle(slotX + 21, slotY + 23, 5, LIME);
            DrawCircle(slotX + 39, slotY + 23, 5, LIME);

            // quantity
            DrawText(
                TextFormat("x%d", frogCount),
                slotX + 5,
                slotY + slotSize + 5,
                20,
                GOLD
            );
        }
    }
}
