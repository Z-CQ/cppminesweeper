#pragma once

#include <Testable.h>
#include <vector>
#include <MappableObject.h>
#include <Map.h>

class Tile : public Testable {
    public:

        int SurroundingMines;

        Tile(bool Mine, int X, int Y) {
            IsMine = Mine;
            this->X = X;
            this->Y = Y;
        }

        virtual std::string Display() {
            if(Revealed) {
                if(!IsMine)
                    return "[\e[0;92m" + std::to_string(SurroundingMines) + "\e[0m]";
                return "[\e[0;91mX\e[0m]";
            }
            return "[\e[0;93m?\e[0m]";
        }
};