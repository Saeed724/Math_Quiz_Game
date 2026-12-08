#include <iostream>
#include <string>
using namespace std;

enum enlevel { easy = 1, med = 2, hard = 3, mix = 4 };
enum enoper { add = 1, red = 2, mult = 3, dev = 4, mixop = 5 };
struct stquition {
	int num1 = 0;
	int num2 = 0;
	enoper oper;
	enlevel level;
	int playerans;
	int rightans;
	bool itisright;
};
struct stquiz {
	stquition quistionlist[100];
	int numofrightans = 0;
	int numofwrongans = 0;
	enlevel level;
	enoper oper;
	int numofquistion;
	bool isbass = false;
};
int randnum(int from, int to) {

	return rand() % (to - from + 1) + from;
}
int readplayerans() {
	int num;
	cin >> num;
	return num;
}
string getoper(enoper oper) {
	string arr[5]{ " + "," - "," * "," / "," mix " };
	return arr[oper - 1];
}
enlevel askforlevel() {
	int num;
	cout << "\nwhat the livil you need to play ? [1]easy ,[2]mid ,[3]hard , [4] mix : ";
	cin >> num;
	return enlevel(num);
}
int askforquistion() {
	int num;
	cout << "\nhow many quistion you need ? : ";
	cin >> num;
	return num;
}
string getlevel(enlevel level) {
	string arr[4]{ " easy "," med ", " hard "," mix " };
	return arr[level - 1];
}
enoper askforoper() {
	int num;
	cout << " what your oper ? : [1]add ,[2]reduce , [3]mult , [4]dev ,[5]mix :  ";
	cin >> num;
	return enoper(num);
}
void correctans(stquiz& quiz, int numq) {
	if (quiz.quistionlist[numq].playerans != quiz.quistionlist[numq].rightans) {
		cout << "\nwrong answer :(";
		quiz.numofwrongans++;
		cout << "\n the right aswer is : \a" << quiz.quistionlist[numq].rightans << endl;
		system("color 4F");
	}
	else {
		cout << "\nright answer :) ";
		quiz.numofrightans++;
		system("color 2F");
	}
}
void printquistion(stquiz& quiz, int num) {
	cout << "\n\n";
	cout << "_____________________________\n";
	cout << quiz.quistionlist[num].num1 << endl;
	cout << quiz.quistionlist[num].num2 << "  ";
	cout << getoper(quiz.quistionlist[num].oper);
	cout << "\n______________________________\n";
}
void askandrightans(stquiz& quiz) {
	for (int numofquistion = 0;numofquistion < quiz.numofquistion;numofquistion++) {
		printquistion(quiz, numofquistion);
		quiz.quistionlist[numofquistion].playerans = readplayerans();
		correctans(quiz, numofquistion);
	}
	if (quiz.numofrightans >= quiz.numofwrongans) {
		quiz.isbass = true;
	}
	else {
		quiz.isbass = false;
	}
}
int simpleculclate(int num1, int num2, enoper oper) {
	switch (oper) {
	case enoper::add:
		return num1 + num2;
	case enoper::dev:
		return num1 / num2;
	case enoper::mult:
		return num1 * num2;
	case enoper::red:
		return num1 - num2;
	default:
		return num1 + num2;
	}
}
string finalresult(stquiz quiz) {
	if (quiz.isbass == true) {
		return " you are pass :) ";
	}
	else {
		return "you are fail :( ";
	}
}
void printfinalresult(stquiz quiz) {
	cout << "\n___________________________________";
	cout << "\nyour final result : " << finalresult(quiz);
	cout << "\n___________________________________";
	cout << "\nthe number of quistion : " << quiz.numofquistion;
	cout << "\nquistion level : " << getlevel(quiz.level);
	cout << "\nthe operetion : " << getoper(quiz.oper);
	cout << "\nthe number of right  quistion : " << quiz.numofrightans;
	cout << "\nthe number of wrong quistion : " << quiz.numofwrongans;
	cout << endl;
}
stquition genaretequistion(enlevel level, enoper oper) {
	stquition quition;
	if (level == enlevel::mix) {
		level = enlevel(randnum(1, 3));
	}
	if (oper == enoper::mixop) {
		oper = enoper(randnum(1, 4));
	}
	switch (level) {
	case enlevel::easy:
		quition.num1 = randnum(1, 10);
		quition.num2 = randnum(1, 10);
		break;
	case enlevel::med:
		quition.num1 = randnum(11, 49);
		quition.num2 = randnum(11, 49);
		break;
	case enlevel::hard:
		quition.num1 = randnum(50, 99);
		quition.num2 = randnum(50, 99);
		break;

	}
	quition.level = level;
	quition.oper = oper;
	quition.rightans = simpleculclate(quition.num1, quition.num2, quition.oper);
	return quition;
}
void genaretequiz(stquiz& quiz) {
	for (int quistion = 0;quistion < quiz.numofquistion;quistion++) {
		quiz.quistionlist[quistion] = genaretequistion(quiz.level, quiz.oper);

	}
}

void playgame() {
	stquiz quiz;
	quiz.numofquistion = askforquistion();
	quiz.level = askforlevel();
	quiz.oper = askforoper();
	genaretequiz(quiz);
	askandrightans(quiz);
	printfinalresult(quiz);
}
void resetscreen() { 
	system("cls");
	system("color 0F");
}
void startgame() {
	char playagain = ' ';
	do {
		resetscreen();
		playgame();
		cout << "\n did you need to play again ? y/n ";
		cin >> playagain;
	} while (playagain == 'y' || playagain == 'Y');
}

int main() {
	srand((unsigned)time(NULL));
	startgame();
}