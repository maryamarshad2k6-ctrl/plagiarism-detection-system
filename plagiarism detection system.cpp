#include <iostream>
#include <fstream>
#include <string>
using namespace std;


void LPS(string pat, int lps[])
{
    int len = 0;
    lps[0] = 0;

    int i = 1;
    while (i < pat.length())
    {
        if (pat[i] == pat[len])
        {
            len++;
            lps[i] = len;
            i++;
        }
        else
        {
            if (len != 0)
                len = lps[len - 1];
            else
            {
                lps[i] = 0;
                i++;
            }
        }
    }
}

bool KMP(string text, string pat)
{
    int n = text.length();
    int m = pat.length();

    int lps[m];
    LPS(pat, lps);

    int i = 0, j = 0;

    while (i < n)
    {
        if (text[i] == pat[j])
        {
            i++;
            j++;
        }

        if (j == m)
            return true;

        else if (i < n && text[i] != pat[j])
        {
            if (j != 0)
                j = lps[j - 1];
            else
                i++;
        }
    }
    return false;
}


long long getHash(string s)
{
    long long h = 0;
    for (int i = 0; i < s.length(); i++)
        h = (h * 31 + s[i]) % 1000000007;
    return h;
}


string readFile(string filename)
{
    ifstream file(filename);
    string text, line;

    while (getline(file, line))
        text += line + " ";

    file.close();
    return text;
}


int main()
{
    string original = readFile("original.txt");
    string student  = readFile("student.txt");

    if (original == "" || student == "")
    {
        cout << "File not found or empty!"<<endl;
        return 0;
    }

    int total = 0, copied = 0;
    string line = "";

    cout << " Plagiarism Report "<<endl;

    for (int i = 0; i <= student.length(); i++)
    {
        if (student[i] == '.' || i == student.length())
        {
            total++;
            if (KMP(original, line))
            {
                copied++;
                cout << "Copied: " << line << endl;
            }
            line = "";
        }
        else
            line += student[i];
    }

    double percent = (double)copied / total * 100;

    cout << "Total Sentences : " << total<<endl;
    cout << "Copied Sentences: " << copied<<endl;
    cout << "Plagiarism %    : " <<endl<< percent << "%"<<endl;

    if (percent > 40)
        cout << "Result: HIGH PLAGIARISM"<<endl;
    else
        cout << "Result: ACCEPTABLE"<<endl;

    return 0;
}
