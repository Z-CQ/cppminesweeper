#include <stdio.h>
#include <iostream>
#include <Map.h>

using namespace std;

#define WIDTH 9
#define HEIGHT 6
#define CHANCE 18

int main()
{
    bool GameOver = false;

    Map* GameMap = new Map(WIDTH, HEIGHT, CHANCE);
    
    int TotalTiles = WIDTH * HEIGHT;
    int Mines = GameMap->NumMines;
    int TilesTested = 0;

    cout << "Number of Mines: " << Mines << endl;

    while(!GameOver)
    {
        GameMap->DisplayTiles();
        int XToTest;
        cout << endl << "X coordinate to test: ";
        cin >> XToTest;
        int YToTest;
        cout << "Y coordinate to test: ";
        cin >> YToTest;

        if(GameMap->CoordsInRange(XToTest - 1, YToTest - 1)) {
            bool Mine = GameMap->TestTile(XToTest - 1, YToTest - 1, false, TilesTested);
            if(Mine) {
                GameOver = true;
                GameMap->DisplayTiles();
                cout << endl << "You hit a mine!" << endl;
		return -1;
            } else {
                if(TilesTested == TotalTiles - Mines) {
                    GameOver = true;
                    GameMap->DisplayTiles();
                    cout << endl << "You won!" << endl;
		    return 0;
                }
            }
        }
    }
    

    //return 0;
}
