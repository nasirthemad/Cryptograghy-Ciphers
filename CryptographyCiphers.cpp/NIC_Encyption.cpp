#include <iostream>
#include <string>
#include <cmath>
#include <vector>

using namespace std;

int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

string Message(string msg) 
{ 
    cout << "Enter the Plain text: ";
    getline(cin, msg);

    for (int i = 0; i < msg.length(); i++) {
        msg[i] = toupper(msg[i]);
    }

    return msg;
}

void generateKeys(int p, int q,int & n ,int & publicKey, int & privateKey) 
{
     n = p * q;
    int phi = (p - 1) * (q - 1);
    publicKey = 7; 
    for (privateKey = 2; privateKey < phi; privateKey++) 
    {
        if (gcd(privateKey, phi) == 1 && (publicKey * privateKey) % phi == 1)
        {
            break;
        }
    }
  
}

void cipherEncryption(string msg, int publicKey, int n) {
    string encryptedMsg = "";
    for (char& c : msg) {
        int m = c - 'A' + 1;
        int encryptedChar = pow(m, publicKey);
        encryptedChar %= n;
        encryptedMsg += to_string(encryptedChar) + " ";
    }
    cout << "Encrypted message: " << encryptedMsg << endl;
}

void cipherDecryption(string msg, int privateKey, int n) {
    string decryptedMsg = "";
    size_t pos = 0;
    while ((pos = msg.find(' ')) != string::npos) 
    {
        int encryptedChar = stoi(msg.substr(0, pos));
        int decryptedChar = pow(encryptedChar, privateKey);
        decryptedChar %= n;
        decryptedMsg += static_cast<char>(decryptedChar - 1 + 'A');
        msg.erase(0, pos + 1);
    }
    cout << "Decrypted message: " << decryptedMsg << endl;
}

int main() 
{
    int p = 71;
    int q = 89;
    int n;
    int publicKey, privateKey;
    string msg;
  
    cout << "Enter your plaintext:" << endl;
    int choice;
    cout << "1. Encrypt" << endl << "2. Decrypt" << endl << "Enter: ";
    cin >> choice;
    cin.ignore();

    if (choice == 1) {
        cout << "Encryption" << endl;
        string encryptedMsg = Message(msg);
        generateKeys(p, q,n, publicKey, privateKey);
        cipherEncryption(encryptedMsg, publicKey, p * q);
    }
    else if (choice == 2) {
        cout << "Decryption" << endl;
        string decryptedMsg = Message(msg);
        generateKeys(p, q,n, publicKey, privateKey);
        cipherDecryption(decryptedMsg, privateKey, p * q);
    }
    else {
        cout << "Invalid Input" << endl;
    }

    return 0;
}