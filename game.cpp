#include "util.h"
#include <iostream>
#include <fstream>
#include <cstdio>
using namespace std;
char board[3][3]={
    {' ',' ',' '},
    {' ',' ',' '},
    {' ',' ',' '}
};
char player='X';
bool gameOver=false;
bool resultSaved=false;
int screen=0;
struct Score{
    int xWins;
    int oWins;
    int draws;
};
Score scores={0,0,0};
Score *ptr=&scores;
bool checkWinner();
void saveScores();
void loadScores(){
    ptr->xWins=0;
    ptr->oWins=0;
    ptr->draws=0;
    ifstream file("stats.txt");
    if(file.is_open()){
        if(!(file>>ptr->xWins>>ptr->oWins>>ptr->draws)){
            ptr->xWins=0;
            ptr->oWins=0;
            ptr->draws=0;
        }
        file.close();
    }
}
void saveScores(){
    ofstream file("stats.txt");
    if(file.is_open())
    {
        file<<ptr->xWins<<endl;
        file<<ptr->oWins<<endl;
        file<<ptr->draws<<endl;
        file.close();
    }
}
void resetGame(){
    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            board[i][j]=' ';
        }
    }
    player='X';
    gameOver=false;
    resultSaved=false;
}
void drawBoard(){
    DrawLine(200,150,200,450,4,colors[WHITE]);
    DrawLine(300,150,300,450,4,colors[WHITE]);
    DrawLine(100,250,400,250,4,colors[WHITE]);
    DrawLine(100,350,400,350,4,colors[WHITE]);
}
void drawX(int x,int y)
{
    DrawLine(x-25,y-25,x+25,y+25,5,colors[CYAN]);
    DrawLine(x-25,y+25,x+25,y-25,5,colors[CYAN]);
}
void drawO(int x,int y)
{
    DrawCircle(x,y,25,colors[RED]);
}
bool checkWinner(){
    for(int i=0;i<3;i++)  {
        if(board[i][0]==player && board[i][1]==player && board[i][2]==player)
            return true;
    }
    for(int i=0;i<3;i++){
        if(board[0][i]==player && board[1][i]==player && board[2][i]==player)
            return true;
    }
    if(board[0][0]==player && board[1][1]==player && board[2][2]==player)
        return true;
    if(board[0][2]==player && board[1][1]==player && board[2][0]==player)
        return true;
    return false;
}
bool checkDraw(){
    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            if(board[i][j]==' ')
                return false;
        }
    }
    return true;
}
void saveResult(){
    if(resultSaved)
        return;
    ofstream file("result.txt",ios::app);
    if(checkWinner())
    {
        if(player=='X')
            ptr->xWins++;
        else
            ptr->oWins++;
        if(file.is_open())
        {
            file<<"Player "<<player<<" Wins!"<<endl;
        }
    }
    else
    {
        ptr->draws++;
        if(file.is_open())
        {
            file<<"Game Draw!"<<endl;
        }
    }
    if(file.is_open())
        file.close();
    saveScores();
    resultSaved=true;
}
void drawMenu(){
    DrawString(220,500,"TIC TAC TOE",colors[CYAN]);
    DrawString(220,400,"START GAME",colors[WHITE]);
    DrawString(220,330,"LEADERBOARD",colors[WHITE]);
    DrawString(220,260,"EXIT GAME",colors[WHITE]);
}
void drawLeaderboard(){
    char text[50];
    DrawString(200,500,"LEADERBOARD",colors[CYAN]);
    sprintf(text,"Player X Wins: %d",ptr->xWins);
    DrawString(200,400,text,colors[WHITE]);
    sprintf(text,"Player O Wins: %d",ptr->oWins);
    DrawString(200,340,text,colors[WHITE]);
    sprintf(text,"Total Draws: %d",ptr->draws);
    DrawString(200,280,text,colors[WHITE]);
    DrawString(200,150,"BACK TO MENU",colors[YELLOW]);
}
void displayGame(){
    drawBoard();
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            int x=150+(j*100);
            int y=200+(i*100);

            if(board[i][j]=='X')
                drawX(x,y);
            else if(board[i][j]=='O')
                drawO(x,y);
        }
    }
    if(gameOver){
        if(checkWinner()){
            char text[30];
            sprintf(text,"Player %c Wins!",player);
            DrawString(200,520,text,colors[GREEN]);
        }
        else{
            DrawString(250,520,"Game Draw!",colors[YELLOW]);
        }
        DrawString(150,80,"Press R to Restart",colors[WHITE]);
        DrawString(150,50,"Press ESC for Menu",colors[WHITE]);
    }
    else{
        char text[30];
        sprintf(text,"Player %c Turn",player);
        DrawString(220,520,text,colors[WHITE]);
    }

    DrawString(150,20,"R: Restart   C: Clear Scores",colors[WHITE]);
}
void display(){
    glClear(GL_COLOR_BUFFER_BIT);
    if(screen==0)
        drawMenu();
    else if(screen==1)
        displayGame();
    else if(screen==2)
        drawLeaderboard();
    glutSwapBuffers();
}
void mouseClick(int button,int state,int x,int y){
    if(button==GLUT_LEFT_BUTTON && state==GLUT_DOWN){
        int mouseX=x;
        int mouseY=600-y;
        if(screen==0){
            if(mouseY>=370 && mouseY<=430){
                resetGame();
                screen=1;
            }
            else if(mouseY>=300 && mouseY<=360){
                screen=2;
            }
            else if(mouseY>=230 && mouseY<=290){
                exit(0);
            }
        }
        else if(screen==2){
            if(mouseY>=120 && mouseY<=180)
                screen=0;
        }
        else if(screen==1){
            if(!gameOver){
                if(mouseX>=100 && mouseX<400 && mouseY>=150 && mouseY<450){
                  int col=(mouseX-100)/100;
                  int row=(mouseY-150)/100;
                    if(board[row][col]==' '){
                        board[row][col]=player;
                        if(checkWinner()){
                            gameOver=true;
                            saveResult();
                        }
                        else if(checkDraw()){
                            gameOver=true;
                            saveResult();
                        }
                        else{
                            if(player=='X')
                                player='O';
                            else
                                player='X';
                        }
                    }
                }
            }
        }
        glutPostRedisplay();
    }
}
void keyboard(unsigned char key,int x,int y){
    if(screen==1){
        switch(key){
            case 'r':
            case 'R':
                resetGame();
                break;
            case 'c':
            case 'C':
                ptr->xWins=0;
                ptr->oWins=0;
                ptr->draws=0;
                saveScores();
                break;
            case 27:
                screen=0;
                break;
        }
    }
    else if(screen==2){
        if(key==27)
            screen=0;
    }
    else if(screen==0){
        if(key==27)
            exit(0);
    }
    glutPostRedisplay();
}
int main(int argc,char**argv){
    loadScores();
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(600,600);
    glutCreateWindow("Tic Tac Toe");
    glClearColor(0.1,0.1,0.1,1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0,600,0,600);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glutDisplayFunc(display);
    glutMouseFunc(mouseClick);
    glutKeyboardFunc(keyboard);
    glutMainLoop();
}
