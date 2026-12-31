#include<stdio.h>
#include<string.h>
#include <ctype.h>
#include<windows.h> // for Sleep(10000) 

#define MAX_PLAYERS 500

char board[3][3];
int cnt=1;

typedef struct Player {
	char name[100];
	int wins;
	int draws;
	int losses;
} player;
player players[MAX_PLAYERS];
int totalPlayers = 0;

void initPlayer(player *p1,player *p2) {  // pass by reference
	p1->wins=0;
	p2->wins=0;
	p1->losses=0;
	p2->losses=0;
	p1->draws=0;
	p2->draws=0;
}

int findPlayer(const char *name) {
	for (int i = 0; i < totalPlayers; i++) {
		if (strcmp(players[i].name, name) == 0) { // found
			return i;
		}
	}

	return -1;
}

void allplayerprofile() {
	printf("\n===== ALL PLAYER PROFILES =====\n");

	if (totalPlayers == 0) {
		printf("No players registered yet!\n");
		return;
	}

	for (int i = 0; i < totalPlayers; i++) {
		printf("\nPlayer Name: %s\n", players[i].name);
		printf("Wins: %d\n", players[i].wins);
		printf("Losses: %d\n", players[i].losses);
		printf("Draws: %d\n", players[i].draws);
	}
}

void initboard() {
	for(int i=0; i<3; i++) {
		for(int j=0; j<3; j++) {
			board[i][j] = '_'; // empty
		}
	}
	cnt=1;
}

int boardFull() {
	for(int i=0; i<3; i++) {
		for(int j=0; j<3; j++) {
			if(board[i][j] == '_') {
				return 0; // yeh cell empty h
			}
		}
	}

	return 1; // board is full
}

void displayBoard() {
	for(int i=0; i<3; i++) {
		for(int j=0; j<3; j++) {
			printf("%c\t",board[i][j]);
		}
		printf("\n\n");
	}
	printf("\n");
}

int checkWinner() {
	int w = 0; // 1->X , 2->O

	if(board[0][0]==board[1][1] && board[1][1]==board[2][2] && board[0][0]!='_') {
		if(board[0][0]=='X') {
			w = 1;
		}
		else w = 2;
	}
	if(board[2][0]==board[1][1] && board[1][1]==board[0][2] && board[0][2]!='_') {
		if(board[2][0]=='X') {
			w = 1;
		}
		else w = 2;
	}




	if(board[0][0]==board[0][1] && board[0][1]==board[0][2] && board[0][0]!='_') {
		if(board[0][0]=='X') {
			w = 1;
		}
		else w = 2;
	}

	if(board[1][0]==board[1][1] && board[1][1]==board[1][2] && board[1][0]!='_') {
		if(board[1][0]=='X') {
			w = 1;
		}
		else w = 2;
	}

	if(board[2][0]==board[2][1] && board[2][1]==board[2][2] && board[2][2]!='_') {
		if(board[2][0]=='X') {
			w = 1;
		}
		else w = 2;
	}




	if(board[0][0]==board[1][0] && board[1][0]==board[2][0] && board[2][0]!='_') {
		if(board[0][0]=='X') {
			w = 1;
		}
		else w = 2;
	}
	if(board[0][1]==board[1][1] && board[1][1]==board[2][1] && board[2][1]!='_') {
		if(board[0][1]=='X') {
			w = 1;
		}
		else w = 2;
	}
	if(board[0][2]==board[1][2] && board[1][2]==board[2][2] && board[2][2]!='_') {
		if(board[0][2]=='X') {
			w = 1;
		}
		else w = 2;
	}

	return w;
}

int Draw() {
	return (boardFull() && checkWinner() == 0);
}

int check(int x) {
	return (x>=1 && x<=9);
}

void makemove(int userinput, char symbol) {

	int i = (userinput-1) / 3;
	int j = (userinput-1) % 3;

	if(board[i][j]=='_') {
		board[i][j] = symbol;
		cnt++;
	}

	else {
		printf("INVALID Move! Please Select Another Position To Move!\n\n");
	}
}

void main() {
	initboard();

	player p1,p2;
	initPlayer(&p1,&p2);


	printf("Enter Player 1 Name ( X ) - ");
	scanf("%99s",p1.name);
	printf("Enter Player 2 Name ( O ) - ");
	scanf("%99s",p2.name);

	int userinput;
	printf("\nRULES - X Moves First , O Moves Second!!\n");
	printf("\nPOSITION GUIDE:\n");
	printf("1\t2\t3\n");
	printf("4\t5\t6\n");
	printf("7\t8\t9\n");
	printf("\n");

	while(checkWinner()==0 && Draw()==0) {
		if(cnt%2==1) printf("%s's Turn - ",p1.name);
		else printf("%s's Turn - ",p2.name);
		scanf("%d",&userinput);

		if(!check(userinput)) {
			printf("Enter Number Between 1 to 9 only!!");
		}
		else {
			if(cnt%2==1) makemove(userinput, 'X');
			else if(cnt%2==0) makemove(userinput, 'O');
			displayBoard();
		}
	}

	int w = checkWinner();

	// Suspense bnao before declaring the winner
	Sleep(10000);  // Wait approximately 10 seconds

	if(w==1) {
		p1.wins++;
		p2.losses++;
		printf("\n%s WINS!!\n\n",p1.name);
	}
	else if(w==2) {
		p2.wins++;
		p1.losses++;
		printf("\n%s WINS!!\n\n",p2.name);
	}
	else {
		p1.draws++;
		p2.draws++;
		printf("\nGAME ENDED WITH A Draw :( \n\n");
	}

	if(findPlayer(p1.name)==-1) players[totalPlayers++]=p1;
	if(findPlayer(p2.name)==-1) players[totalPlayers++]=p2;
	allplayerprofile();

	printf("Play Again? (YES = 1 , NO = 0) : ");
	int pa;
	scanf("%d",&pa);

	if(pa==1) {
		main();
	}
	else {
		printf("\nTHANKS FOR PLAYING!\n\n");
		return;
	}
}
