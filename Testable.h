#pragma once

#include <MappableObject.h>

class Testable : public MappableObject {
    protected:
        bool Revealed = false;

    public:

        virtual void Destroy() {
            if(Revealed)
                return;
            Revealed = true;
        }

        virtual std::string Display() {
            return "X";
        }

        int GetX() { return X; }
        int GetY() { return Y; }

        bool IsRevealed() { return Revealed; }
};