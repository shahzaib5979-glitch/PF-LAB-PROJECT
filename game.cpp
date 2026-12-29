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
bool checkDraw(){
    for (int i=0;i<3;i++){
        for (int j=0;j<3;j++)
        {
            if(board[i][j] == ' ')
              return false;
        }
    }
    return true;
}
// Display game
void display(){
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1,1,1);
    DrawString(230,530,"TIC TAC TOE");
    drawBoard();
    // Draw X and O from array
    for (int i=0;i<3;i++)
    {
        for (int j=0;j<3;j++){ 
         int x =150+j*100;
         int y =400-i*100;
            if(board[i][j]=='X')
                drawX(x,y);
            else if(board[i][j]=='O')
                drawO(x,y);
        }
    }
    // Show current player
    glColor3f(1,1,0);
    if(!gameOver)
    {
     if(player=='X')
        DrawString(230, 480, "Player X Turn");
     else
        DrawString(230, 480, "Player O Turn");
    }
    if(gameOver)
{
    if(checkWinner()){
    if(player=='X')
        DrawString(200,480,"Player X Wins!",colors[GREEN]);
    else
        DrawString(200,480,"Player O Wins!",colors[GREEN]);
    }
    else{
        DrawString(250,480,"Game Draw!",colors[YELLOW]);
    }
}
    glutSwapBuffers();
}
// Mouse click
void mouseClick(int button, int state, int x, int y){
    if (button==GLUT_LEFT_BUTTON && state==GLUT_DOWN){
        int mouseX = x;
        int mouseY = 600 - y;
        if (gameOver)
            return;
        if (mouseX >= 100 && mouseX < 400 &&
            mouseY >= 150 && mouseY < 450)
        {
        int col=(mouseX-100)/100;
        int row=2-(mouseY-150)/100;
          if (board[row][col]==' ') {
            board[row][col]=player;
             if (checkWinner()){
                    gameOver = true;
                    cout << "Player " << player << " Wins!" << endl;
                }
             else if (checkDraw()){
                    gameOver=true;
                    cout<<"Game Draw!"<<endl;
                }
             else{
                if (player=='X')
                    player='O';
                else
                    player='X';
            }      
       }
  }
        glutPostRedisplay();
    }
}
void saveResult(){
    ofstream file("result.txt",ios::app);
    if(file.is_open()){
        if(checkWinner())
            file<<"Player "<<player<<" Wins!"<<endl;
        else
            file<<"Game Draw!"<<endl;
        file.close();
    }
}
int main(int argc,char**argv){
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(600,600);
    glutCreateWindow("Tic Tac Toe");
    glClearColor(0.1,0.1,0.1,1);
    gluOrtho2D(0,600,0,600);
    glutDisplayFunc(display);
    glutMouseFunc(mouseClick);
    glutMainLoop();
}
