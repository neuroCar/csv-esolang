#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <map>

using namespace std;

vector<vector<string>> commands;
map<string, string> variables;

void printV(vector<vector<string>>& v);
void printMap();
void collect(string& filename, vector<vector<string>>& commands);
void process(vector<vector<string>> commands);

int main(int argc, char* argv[]) {
	string fn(argv[1]);
	
	collect(fn, commands);
	// printV(commands);
	process(commands);
	// printMap();

	return 0;
}

void printV(vector<vector<string>>& v) {
	for (vector<string> row : v) {
		for (string col : row) {
			cout << col << " ";
		}
		cout << endl;
	}
}

void printMap() {
	for (auto var : variables) {
		cout << "The value of " << var.first << " is " << var.second << endl;
	}
}

void collect(string& filename, vector<vector<string>>& commands) {
	fstream fs;
	fs.open(filename, fstream::in );

	string text;
	while (getline(fs, text)) {
		auto pos = text.find('#');
		if (pos == string::npos) {
			auto pos = text.find(',');
			string command = text.substr(0, pos), input = text.substr(pos+1);
			commands.push_back({command, input});
		}
	}
	fs.close();
}

void process(vector<vector<string>> commands) {
	for (auto row : commands) {
		if (row[0] == "print") {
			size_t i = 0;
			size_t last = 0;
			while ((i = row[1].find('$',i)) != string::npos) {
				cout << row[1].substr(last, i - last);
				auto start = i+1;
				auto end = row[1].find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_", start);

				string var = row[1].substr(start, end-start);
				cout << variables[var];

				last = end;
				i = end;
			}
			try {
				cout << row[1].substr(last) << endl;
			} catch (exception e) {
				cout << endl;
			}
		} else if (row[0] == "var") {
			auto pos = row[1].find("=");
			string name = row[1].substr(0, pos), value = row[1].substr(pos+1);
			variables[name] = value;
		}
	}
}