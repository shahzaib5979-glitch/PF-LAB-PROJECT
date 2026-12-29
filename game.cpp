#include "util.h"
#include <iostream>
#include <cmath>
#include <fstream>
using namespace std;
char board[3][3]={
    {' ', ' ', ' '},
    {' ', ' ', ' '},
    {' ', ' ', ' '}
};
char player = 'X';
bool gameOver = false;
int windowWidth = 600;
int windowHeight = 600;
void drawText(int x, int y, const char text[]){
    glRasterPos2i(x, y);
    for (int i = 0; text[i] != '\0'; i++){
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
    }
}
void drawBoard(){
DrawLine(200,150,200,450,4,colors[WHITE]);
DrawLine(300,150,300,450,4,colors[WHITE]);
DrawLine(100,250,400,250,4,colors[WHITE]);
DrawLine(100,350,400,350,4,colors[WHITE]);
}
void drawX(int x, int y){
DrawLine(x-25,y-25,x+25,y+25,5,colors[CYAN]);
DrawLine(x-25,y+25,x+25,y-25,5,colors[CYAN]);
}
void drawO(int x, int y){
DrawCircle(x,y,25,colors[RED]);
}
bool checkWinner(){
    // Rows
    for(int i=0;i<3;i++){
    if (board[i][0]==player && board[i][1]==player && board[i][2]==player)
         return true;
    }
    // Columns
    for(int i=0;i<3;i++){
    if (board[0][i]==player && board[1][i]==player && board[2][i] == player)
         return true;
    }
    // Diagonals
    if (board[0][0]==player && board[1][1]==player && board[2][2]==player)
        return true;
    if (board[0][2]==player && board[1][1]==player && board[2][0]==player)
        return true;
    return false;
}
