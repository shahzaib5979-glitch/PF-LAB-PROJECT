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
