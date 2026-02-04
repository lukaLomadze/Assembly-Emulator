#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <cctype>
#include <algorithm>
using namespace std;

string FILENAME;
const int STACKSIZE = 20000;
const int REGISTERCNT = 32;
char stack[STACKSIZE];
int regs[REGISTERCNT];

bool readFile(vector<string> &lines, map<string, int> &titles);
bool processInfo(string &line, map<string, int> &titles, int ind);
bool runProgram(vector<string> &lines, map<string, int> &titles);
bool instruct1(vector<string> &procedure, map<string, int> &titles, int &i, int last);
bool instruct2(vector<string> &procedure, map<string, int> &titles, int &i);
bool instruct3(vector<string> &procedure, map<string, int> &titles, int &i);
bool instruct4(vector<string> &procedure, map<string, int> &titles, int &i);

int main(int argc, char *argv[])
{
    regs[0] = 0;
    regs[2] = STACKSIZE;
    if (argc < 2)
    {
        cerr << "No file found" << endl;
        return 1;
    }
    FILENAME = argv[1];
    vector<string> lines;
    map<string, int> titles;
    if (!readFile(lines, titles))
        return 1;
    regs[1] = lines.size();
    if (!runProgram(lines, titles))
        return 1;
    
    return 0;
}

bool readFile(vector<string> &lines, map<string, int> &titles)
{
    ifstream file(FILENAME);
    if (!file)
    {
        cerr << "Error: Cannot open or find file " << FILENAME << endl;
        return 0;
    }
    string line;
    while (getline(file, line))
    {
        if (!processInfo(line, titles, lines.size()))
            return 0;
        if (line != "")
            lines.push_back(line);
    }
    file.close();
    return 1;
}
string trim(string s)
{
    s.erase(0, s.find_first_not_of(" \t\n\r"));
    s.erase(s.find_last_not_of(" \t\n\r") + 1);
    return s;
}
void eraseCommas(string &s)
{
    for (int i = 0; i < s.length(); i++)
    {
        if (s[i] == ',')
            s.erase(i, 1);
    }
}
bool processInfo(string &line, map<string, int> &titles, int ind)
{
    line = trim(line);
    eraseCommas(line);
    int comment = line.find("#");
    int title = line.find(":");
    int len = line.length();
    if (comment > -1 && comment < len)
        line = line.substr(0, comment);
    if (title > -1 && title < len)
    {
        string t = line.substr(0, title);
        for (int k = 0; k < t.length(); k++)
        {
            t[k] = tolower(t[k]);
        }
        t = trim(t);
        if (titles[t] != 0)
        {
            cerr << "Error: cannot have 2 functions with same name!" << endl;
            return 0;
        }
        titles[t] = ind;
    }
    if(line==".text") line ="";
    return 1;
}

int getRegInd(string s)
{
    int n = 0;
    if (s == "ra")
        return 1;
    else if (s == "sp")
        return 2;
    else if (s == "zero")
        return 0;
    else
    {
        if (s[0] == 'a')
            n = 10;
        else if (s[0] == 'x')
            n = 0;
    }
    n += stoi(s.substr(1));
    return n;
}

int getMemInd(string s)
{
    int l = s.find('(');
    int r = s.find(')');
    int len = s.length();
    int n = stoi(s.substr(0, l));
    s.erase(0, l + 1);
    s.erase(len - 2 - l, 1);
    int nn = getRegInd(s);
    n += regs[nn];
    return n;
}

bool runProgram(vector<string> &lines, map<string, int> &titles)
{
    for (int i = 0; i < lines.size(); i++)
    {
        stringstream st(lines[i]);
        string curr;
        vector<string> procedure;
        while (getline(st, curr, ' '))
        {
            for (int k = 0; k < curr.length(); k++)
            {
                curr[k] = tolower(curr[k]);
            }

            if (curr != "")
            {
                if (curr == ":")
                {
                    procedure.pop_back();
                    break;
                }
                if (curr[curr.length() - 1] == ':')
                    break;
                procedure.push_back(curr);
            }
        }

        switch (procedure.size())
        {
        case 0:
            break;
        case 1:
            if (!instruct1(procedure, titles, i, lines.size()))
                return 0;
            break;
        case 2:
            if (!instruct2(procedure, titles, i))
                return 0;
            break;
        case 3:
            if (!instruct3(procedure, titles, i))
                return 0;
            break;
        case 4:
            if (!instruct4(procedure, titles, i))
                return 0;
            break;

        default:
            cerr << "Error: Unnown instruction" << endl;
            return 0;
        }
    }
    return 1;
}

bool instruct1(vector<string> &procedure, map<string, int> &titles, int &i, int last)
{
    if (procedure[0] == "ret")
    {
        i = regs[getRegInd("ra")];
    }
    else if (procedure[0] == "ecall")
    {
        if (regs[getRegInd("a0")] == 1)
            cout << regs[getRegInd("a1")] << endl;
        if (regs[getRegInd("a0")] == 10)
            i = last;
        if (regs[getRegInd("a0")] == 11)
            cout << *(char *)&regs[getRegInd("a1")] << endl;
    }
    
    return 1;
}
bool instruct2(vector<string> &procedure, map<string, int> &titles, int &i)
{
    if (procedure[0] == "call")
    {
        if (!titles[procedure[1]])
        {
            cout << "Error: Unnown function or title" << endl;
            return 0;
        }
        regs[getRegInd("ra")] = i;
        i = titles[procedure[1]];
    }
    else if (procedure[0] == "j")
    {
        if (!titles[procedure[1]])
        {
            cout << "Error: Unnown function or title" << endl;
            return 0;
        }
        i = titles[procedure[1]];
    }
    
    return 1;
}
bool instruct3(vector<string> &procedure, map<string, int> &titles, int &i)
{
    if (procedure[0] == "li")
    {
        regs[getRegInd(procedure[1])] = stoi(procedure[2]);
    }
    else if (procedure[0] == "lw")
    {
        regs[getRegInd(procedure[1])] = *(int *)&stack[getMemInd(procedure[2])];
    }
    else if (procedure[0] == "lh")
    {
        regs[getRegInd(procedure[1])] = *(short *)&stack[getMemInd(procedure[2])];
    }
    else if (procedure[0] == "lb")
    {
        regs[getRegInd(procedure[1])] = *(char *)&stack[getMemInd(procedure[2])];
    }
    else if (procedure[0] == "sw")
    {
        *(int *)&stack[getMemInd(procedure[2])] = (int)regs[getRegInd(procedure[1])];
    }
    else if (procedure[0] == "sh")
    {
        *(short *)&stack[getMemInd(procedure[2])] = (short)regs[getRegInd(procedure[1])];
    }
    else if (procedure[0] == "sb")
    {
        *(char *)&stack[getMemInd(procedure[2])] = (char)regs[getRegInd(procedure[1])];
    }
    else if (procedure[0] == "mv")
    {
        regs[getRegInd(procedure[1])] = regs[getRegInd(procedure[2])];
    }
    else if (procedure[0] == "beqz")
    {
        if (regs[getRegInd(procedure[1])] == 0)
        {
            if (!titles[procedure[2]])
            {
                cout << "Error: Unnown function or title" << endl;
                return 0;
            }
            i = titles[procedure[2]];
        }
    }
    return 1;
}

bool instruct4(vector<string> &procedure, map<string, int> &titles, int &i)
{
    if (procedure[0] == "addi")
    {
        regs[getRegInd(procedure[1])] = regs[getRegInd(procedure[2])] + stoi(procedure[3]);
    }
    else if (procedure[0] == "add")
    {
        regs[getRegInd(procedure[1])] = regs[getRegInd(procedure[2])] + regs[getRegInd(procedure[3])];
    }
    else if (procedure[0] == "mul")
    {
        regs[getRegInd(procedure[1])] = regs[getRegInd(procedure[2])] * regs[getRegInd(procedure[3])];
    }
    else if (procedure[0] == "div")
    {
        regs[getRegInd(procedure[1])] = regs[getRegInd(procedure[2])] / regs[getRegInd(procedure[3])];
    }
    else if (procedure[0] == "sub")
    {
        regs[getRegInd(procedure[1])] = regs[getRegInd(procedure[2])] - regs[getRegInd(procedure[3])];
    }
    else if (procedure[0] == "blt")
    {
        if (regs[getRegInd(procedure[1])] < regs[getRegInd(procedure[2])])
        {
            if (!titles[procedure[3]])
            {
                cout << "Error: Unnown function or title" << endl;
                return 0;
            }
            i = titles[procedure[3]];
        }
    }
    else if (procedure[0] == "ble")
    {
        if (regs[getRegInd(procedure[1])] <= regs[getRegInd(procedure[2])])
        {
            if (!titles[procedure[3]])
            {
                cout << "Error: Unnown function or title" << endl;
                return 0;
            }
            i = titles[procedure[3]];
        }
    }
    else if (procedure[0] == "beq")
    {
        if (regs[getRegInd(procedure[1])] == regs[getRegInd(procedure[2])])
        {
            if (!titles[procedure[3]])
            {
                cout << "Error: Unnown function or title" << endl;
                return 0;
            }
            i = titles[procedure[3]];
        }
    }
    else if (procedure[0] == "bne")
    {
        if (regs[getRegInd(procedure[1])] != regs[getRegInd(procedure[2])])
        {
            if (!titles[procedure[3]])
            {
                cout << "Error: Unnown function or title" << endl;
                return 0;
            }
            i = titles[procedure[3]];
        }
    }
    else if (procedure[0] == "bgt")
    {
        if (regs[getRegInd(procedure[1])] > regs[getRegInd(procedure[2])])
        {
            if (!titles[procedure[3]])
            {
                cout << "Error: Unnown function or title" << endl;
                return 0;
            }
            i = titles[procedure[3]];
        }
    }
    else if (procedure[0] == "bge")
    {
        if (regs[getRegInd(procedure[1])] >= regs[getRegInd(procedure[2])])
        {
            if (!titles[procedure[3]])
            {
                cout << "Error: Unnown function or title" << endl;
                return 0;
            }
            i = titles[procedure[3]];
        }
    }
    else if (procedure[0] == "rem")
    {
        regs[getRegInd(procedure[1])] = regs[getRegInd(procedure[2])] % regs[getRegInd(procedure[3])];
    }
    
    return 1;
}