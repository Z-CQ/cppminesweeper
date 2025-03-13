#pragma once

#include <vector>
#include <Tile.h>
#include <ctime>
#include <cstdlib>
#include <iostream>

class Map {
    private:
        std::vector<std::vector<Tile*>> Layout;

    public:
        int NumMines = 0;

        Map(int Width, int Height, int ChanceForMine) {
            std::srand(std::time(0));

            for(int row = 0; row < Height; row++) {
                std::vector<Tile*> RowToAdd;
                for(int col = 0; col < Width; col++) {
                    bool Mine = std::rand() % (100 - 2) <= ChanceForMine;
                    if(Mine)
                        NumMines++;
                    Tile* Obj = new Tile(Mine, col, row);
                    RowToAdd.push_back(Obj);
                }
                Layout.push_back(RowToAdd);
            }


            for(int row = 0; row < Height; row++) {
                for(int col = 0; col < Width; col++) {
                    int Count = 0;
                    std::vector<Tile*> Tiles = GetAdjacentTiles(col, row);
                    for(Tile* Obj : Tiles)
                    {
                        if(Obj->IsMine)
                            Count++;
                    }
                    Layout[row][col]->SurroundingMines = Count;
                }
            }
        }


        void DisplayTiles()
        {
            std::cout << "   ";
            for(int i = 0; i < Layout[0].size(); i++)
                std::cout << std::to_string(i + 1) + "  ";
            std::cout << std::endl;
            for(int row = 0; row < Layout.size(); row++) {
                std::cout << std::to_string(row + 1) + " ";
                std::vector<Tile*> RowToAdd;
                for(int col = 0; col < Layout[row].size(); col++) {
                    std::cout << Layout[row][col]->Display();
                }
                std::cout << std::endl;
            }
        }



        std::vector<Tile*> GetAdjacentTiles(int X, int Y) {
            std::vector<Tile*> Tiles;

            if(!CoordsInRange(X, Y))
                return Tiles;

            // Left Column
            if(X > 0) {
                Tiles.push_back(Layout[Y][X - 1]);
                if(Y > 0)
                    Tiles.push_back(Layout[Y - 1][X - 1]);
                if(Y < Layout.size() - 1)
                    Tiles.push_back(Layout[Y + 1][X - 1]);
            }

            // Current Column
            if(Y > 0)
                Tiles.push_back(Layout[Y - 1][X]);
            if(Y < Layout.size() - 1)
                Tiles.push_back(Layout[Y + 1][X]);

            // Right Column
            if(X < Layout[Y].size() - 1) {
                Tiles.push_back(Layout[Y][X + 1]);
                if(Y > 0)
                    Tiles.push_back(Layout[Y - 1][X + 1]);
                if(Y < Layout.size() - 1)
                    Tiles.push_back(Layout[Y + 1][X + 1]);
            }
            
            return Tiles;
        }


        bool TestTile(int X, int Y, bool Recursive, int &TilesMined)
        {
            Layout[Y][X]->Destroy();
            TilesMined++;

            std::srand(std::time(0));

            if(!Layout[Y][X]->IsMine && !Recursive) {
                std::vector<Tile*> Adjacent = GetAdjacentTiles(X, Y);
                for(Tile* T : Adjacent) {
                    if(!T->IsMine && !T->IsRevealed() && std::rand() % (100 - 2) <= 30) {
                        TestTile(T->GetX(), T->GetY(), true, TilesMined);
                    }
                }
            }

            return Layout[Y][X]->IsMine;
        }




        bool CoordsInRange(int X, int Y) {
            if(Y < 0 || Y > Layout.size() - 1)
                return false;
            if(X < 0 || X > Layout[Y].size() - 1)
                return false;

            return true;
        }
};
