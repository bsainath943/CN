#include <iostream>
#include <string>
#include <vector>
using namespace std;
long long gcd(long long a, long long b)
{
    while (b)
    {
        long long t = b;
        b = a % b;
        a = t;
    }
    return a;
}
long long modPow(long long base, long long exp, long long mod)
{
    long long result = 1;
    base %= mod;
    while (exp > 0)
    {
        if (exp & 1)
            result = (result * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return result;
}
int main()
{
    const long long p = 17, q = 23;
    const long long n = p * q;
    const long long phi = (p - 1) * (q - 1);
    const long long e = 3, d = 235;
    if (gcd(e, phi) != 1)
    {
        cout << "Invalid public exponent\n";
        return 0;
    }
    cout << "Public Key: (" << e << ", " << n << ")\n";
    cout << "Private Key: (" << d << ", " << n << ")\n";
    string plaintext;
    cout << "Enter plaintext: ";
    getline(cin, plaintext);
    vector<long long> cipher;
    for (unsigned char ch : plaintext)
        cipher.push_back(modPow(ch, e, n));
    cout << "Ciphertext: ";
    for (auto x : cipher)
        cout << x << " ";
    cout << '\n';
    string decrypted;
    for (auto x : cipher)
        decrypted += char(modPow(x, d, n));
    cout << "Decrypted Plaintext: " << decrypted << '\n';
    return 0;
}
