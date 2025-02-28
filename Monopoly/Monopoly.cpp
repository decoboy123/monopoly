

#include <iostream>
#include <string>
using namespace std;

int main()
{
	int players; 

	cout << "************************MONOPOLY**********************************" << '\n';
	cout << "             Welcome! This is our game of Monopoly!               " << '\n';
	cout << "        Please enter the number of players playing today! (2-4):  " << '\n';
	cin >> players;

	if (players == 2) {
		std::string p1;
		std::string p2;
		cout << "Please enter the name of each player: " << '\n';
		cin >> p1, p2;
		cout << "Welcome to Monopoly " << p1 << " and " << p2 << "!" << '\n';
	}
	else if (players == 3) {
		std::string p3;
		std::string p4;
		std::string p5;
		cout << "Please enter the name of each player: " << '\n';
		cin >> p3, p4, p5;
		cout << "Welcome to Monopoly " << p3 << ", " << p4 << " and " << p5 << "!" << '\n';
	}
	else if (players == 4) {
		std::string p6;
		std::string p7;
		std::string p8;
		std::string p9;
		cout << "Please enter the name of each player: " << '\n';
		cin >> p6, p7, p8, p9;
		cout << "Welcome to Monopoly " << p6 << ", " << p7 << ", " << p8 << " and " << p9 << "!" << '\n';
	}
	else {
		cout << "NO YOU DELINQUENT! Please try again and enter a number from (2-4): " << '\n';
	}

}

