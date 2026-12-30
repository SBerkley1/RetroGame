#include "InventoryUI.h"

void InventoryUI::Draw(const Player &player, int screenWidth, int screenHeight) const
{
    const int panelWidth = 500;
    const int panelHeight = 350;

    const int panelX = (screenWidth - panelWidth) / 2;
    const int panelY = (screenHeight - panelHeight) / 2;

    DrawRectangle(panelX, panelY, panelWidth, panelHeight, DARKBLUE);
    DrawRectangleLines(panelX, panelY, panelWidth, panelHeight, GOLD);

    DrawText("INVENTORY", panelX + 20, panelY + 20, 24, GOLD);  // (string, x, y, fontSize, color)

    const int slotSize = 60;
    const int slotSpacing = 20;
    const int totalWidth = (slotSize * 5) + (slotSpacing * 4);

    const int startX = panelX + (panelWidth - totalWidth) / 2;
    const int slotY = panelY + 100;

    int keyCount = player.GetQuantity(ItemType::key);
    // will need to replace 5 with a variable later
    for (int i = 0; i < 5; ++i) {
        int slotX = startX + i * (slotSize + slotSpacing);

        DrawRectangle(slotX, slotY, slotSize, slotSize, DARKGRAY);
        DrawRectangleLines(slotX, slotY, slotSize, slotSize, GOLD);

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

    }
}
