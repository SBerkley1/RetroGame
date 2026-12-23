#ifndef LEVELFACTORY_CLASS_H
#define LEVELFACTORY_CLASS_H

#include <map>
#include <vector>

#include "Level.h"

class LevelFactory {
public:
    LevelFactory(int tileSize);

    Level CreateLevel(Environment environment, int levelNumber) const;

    int GetLevelCount(Environment environment) const;

private:
    
    std::map<Environment, std::vector<Level>> levels;
};



#endif // LEVELFACTORY_CLASS_H