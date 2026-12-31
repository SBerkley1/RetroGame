#include "Player.h"


Player::Player(float speed, int width, int height, Color color)
    : speed {speed}, color {color}
{
    this->bounds = {0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height)}; // (x, y, width, height)
}

void Player::Update(const std::vector<Rectangle> &obstacles, int screenWidth, int screenHeight)
{
    float distance = this->speed * GetFrameTime();
    float previousX = this->bounds.x;
    float previousY = this->bounds.y;

    // right
    if (IsKeyDown(KEY_RIGHT)) {
        this->bounds.x += distance;
        this->facing = Direction::right;

        if (this->bounds.x >= screenWidth - this->bounds.width) {
            this->bounds.x = screenWidth - this->bounds.width;
        }

        // check if collision while moving right
        for (const auto& obstacle : obstacles) {
            if (CheckCollisionRecs(this->bounds, obstacle)) {
                if (previousX + this->bounds.width <= obstacle.x) {
                    this->bounds.x = obstacle.x - this->bounds.width;
                    break;
                }
            }            
        }
    }

    // left
    if (IsKeyDown(KEY_LEFT)) {
        this->bounds.x -= distance;
        this->facing = Direction::left;

        if (this->bounds.x <= 0) {
            this->bounds.x = 0;
        }

        // check if collision while moving left
        for (const auto& obstacle : obstacles) {
            if (CheckCollisionRecs(this->bounds, obstacle)) {
                if (previousX >= obstacle.x + obstacle.width) {
                    this->bounds.x = obstacle.x + obstacle.width;
                    break;
                }
            }
        }
    }

    // up
    if (IsKeyDown(KEY_UP)) {
        this->bounds.y -= distance;
        this->facing = Direction::up;

        if (this->bounds.y <= 0) {
            this->bounds.y = 0;
        }

        // check if collision while moving up
        for (const auto& obstacle : obstacles) {
            if (CheckCollisionRecs(this->bounds, obstacle)) {
                if (previousY >= obstacle.y + obstacle.height) {
                    this->bounds.y = obstacle.y + obstacle.height;
                    break;
                }
            }
        }
    }

    // down
    if (IsKeyDown(KEY_DOWN)) {
        this->bounds.y += distance;
        this->facing = Direction::down;

        if (this->bounds.y >= screenHeight - this->bounds.height) {
            this->bounds.y = screenHeight - this->bounds.height;
        }

        // check if collision while moving down
        for (const auto& obstacle : obstacles) {
            if (CheckCollisionRecs(this->bounds, obstacle)) {
                if (previousY + this->bounds.height <= obstacle.y) {
                    this->bounds.y = obstacle.y - this->bounds.height;
                    break;
                }
            }
        }
    }    
}

void Player::Draw() const
{
    DrawRectangle(bounds.x, bounds.y, static_cast<float>(bounds.width)
              , static_cast<float>(bounds.height), color);
}

void Player::SetPosition(Vector2 position)
{
    this->bounds.x = position.x;
    this->bounds.y = position.y;
}

bool Player::IsValidPosition(const std::vector<Rectangle> &obstacles) const
{
    // check if spawning in an open space
    for (const auto& obstacle : obstacles) {
        if (CheckCollisionRecs(bounds, obstacle)) {
            return false;
        }
    }
    
    return true;
}

Rectangle Player::GetInteractionPosition() const
{
    Rectangle area{};

    switch (facing) {
        case Direction::up:
            area = {
                bounds.x,
                bounds.y - 1.0f,
                bounds.width,
                2.0f
            };
            break;

        case Direction::down:
            area = {
                bounds.x,
                bounds.y + bounds.height - 1.0f,
                bounds.width,
                2.0f
            };
            break;

        case Direction::left:
            area = {
                bounds.x - 1.0f,
                bounds.y,
                2.0f,
                bounds.height
            };
            break;

        case Direction::right: 
            area = {
                bounds.x + bounds.width - 1.0f,
                bounds.y,
                2.0f,
                bounds.height
            };
            break;
        
    }

    return area;
}

Direction Player::GetFacingDirection() const
{
    return this->facing;
}

Rectangle Player::GetBounds() const
{
    return this->bounds;
}

void Player::AddItem(ItemType type, int quantity)
{
    inventory.AddItem(type, quantity);
}

bool Player::RemoveItem(ItemType type)
{
    return inventory.RemoveItem(type);
}

int Player::GetQuantity(ItemType type) const
{
    return inventory.GetQuantity(type);
}

const std::vector<ItemStack> &Player::GetInventoryItems() const
{
    return inventory.GetItems();
}

int Player::GetHealth() const
{
    return this->health;
}

int Player::GetMaxHealth() const
{
    return this->maxHealth;
}

void Player::TakeDamage(int amount)
{
    if (amount <= 0) {
        return;
    }

    this->health -= amount;

    if (health < 0) {
        this->health = 0;
    }
}

void Player::Heal(int amount)
{
    if (amount <= 0) {
        return;
    }

    this->health += amount;

    if (this->health > this->maxHealth) {
        health = maxHealth;
    }
}
