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
