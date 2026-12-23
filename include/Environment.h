#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

enum class Environment {
    dungeon = 0,
    openPlain,
    swamp,
    COUNT
};

inline Environment& operator++(Environment& environment)
{
    environment = static_cast<Environment>(
        (static_cast<int>(environment) + 1) % static_cast<int>(Environment::COUNT)
    );

    return environment;
}

#endif // ENVIRONMENT_H