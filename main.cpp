#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

int main() {
	ifstream inputFile;
	ofstream outputFile;

	inputFile.open("input.txt", ios::in);
	outputFile.open("output.txt", ios::out);

	if (!inputFile) {
		cerr << "Error opening input file." << endl;
		return -1;
	}

	if (!outputFile) {
		cerr << "Error opening output file." << endl;
		return -1;
	}

	int inital=0;//初始数字
	int width=0;//数字宽度（位数）
	//默认为0填充，故不设置padding/fill
	cout << "请输入初始数字和数字宽度/位数;" << endl;
	cin >> inital >> width;
	cout << "是否要增加<a>标签" << endl;
	int opt;
	cin >> opt;
	if (inital < 0) {
		cerr << "Invalid input. Please enter a non-negative integer." << endl;
		return -1;
	}
	if (width < 1) {
		cerr << "Invalid input. Please enter a positive integer for width." << endl;
		return -1;
	}

	string Line="";

	while (getline(inputFile, Line)) {
		//删除编号前的制表符/空格
		//提取元素/非空格字符
		for (int i = 0; i < Line.length(); i++) {
			if (Line[i] == '\t' || Line[i] == ' ') {
				Line.erase(i, 1);
				i--;
			}
			//直到遇到首个非空格/制表字符，结束删除
			else {
				break;
			}
		}
		//改编号输出
		if (inital) {
			outputFile << setw(width) << setfill('0') << inital << '-';
			inital++;
		}//如果初始数字为0，则不输出编号
		//将剩余的行内容输出到文件中
		//outputFile << "||";//添加2个竖线分隔符
		if (opt) {//如果选择增加<a>标签
			stringstream ss(Line);
			vector<string> elements;
			string tmp;
			while (getline(ss, tmp, '\t')) {
				elements.push_back(tmp);
			}
			string code, work, character;
			if (elements.size() < 3) {
				cerr << "Error: Not enough elements in line: " << Line << endl;
				cerr << "Line" << elements[0] << "need invoked" << endl;
				continue;
			}
			code = elements[0];
			work = elements[1];
			character = elements[2];
			elements.clear();
			outputFile << code << "||" << work <<"--" << character << endl;
		}
		else outputFile << Line << endl;
	}
	inputFile.close();
	outputFile.close();

	int x;
	cin >> x;
	return 0;
}