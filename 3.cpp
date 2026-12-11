#include <iostream>
#include <string>
using namespace std;
string mod2div(string dividend, const string &divisor)
{
    size_t pick = divisor.size();
    string temp = dividend.substr(0, pick);
    while (pick < dividend.size())
    {
        if (temp[0] == '1')
        {
            for (size_t i = 0; i < divisor.size(); ++i)
                temp[i] = (temp[i] == divisor[i]) ? '0' : '1';
        }
        temp.erase(temp.begin());
        temp.push_back(dividend[pick++]);
    }
    if (temp[0] == '1')
    {
        for (size_t i = 0; i < divisor.size(); ++i)
            temp[i] = (temp[i] == divisor[i]) ? '0' : '1';
    }
    temp.erase(temp.begin());
    return temp;
}
int main()
{
    const string generator = "10001000000100001";
    string data;
    cout << "Enter the data bits (binary string): ";
    if (!(cin >> data))
        return 1;
    for (char c : data)
    {
        if (c != '0' && c != '1')
        {
            cout << "Invalid binary input\n";
            return 0;
        }
    }
    string appended = data + string(16, '0');
    string crc = mod2div(appended, generator);
    string codeword = data + crc;
    cout << "Calculated 16-bit CRC: " << crc << '\n';
    cout << "Transmitted codeword: " << codeword << '\n';
    string received;
    cout << "\nEnter received codeword: ";
    if (!(cin >> received))
        return 1;
    if (received.size() != codeword.size() ||
        received.find_first_not_of("01") != string::npos)
    {
        cout << "Invalid codeword length or non-binary input\n";
        return 0;
    }
    string remainder = mod2div(received, generator);
    cout << "Remainder: " << remainder << '\n';
    if (remainder.find('1') == string::npos)
        cout << "No error detected. Data received successfully.\n";
    else
        cout << "Error detected. Received data is corrupted.\n";
    return 0;
}