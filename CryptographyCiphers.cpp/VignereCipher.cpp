#include <iostream>
using namespace std;

string message;
string mappedkey;

void messageAndKey()
{
  string msg;
  cout<< "Enter the Plain text: ";
  getline(cin, msg);
  cin.ignore();

  for(int i=0; i<msg.length(); i++)
    {
      msg[i] = toupper(msg[i]);
    }

  string key;
  cout<< "Enter the Key: ";
  getline(cin, key);
  cin.ignore();

  for(int i=0; i<key.length(); i++)
    {
      key[i] = toupper(key[i]);
    }

  string keyMap = "";
  for(int i=0, j=0; i<msg.length(); i++)
    {
      if(msg[i] == 32)
      {
        keyMap += 32;
      }
      else
      {
        if(j < key.length())
        {
          keyMap += key[j];
          j++;
        }
        else
        {
          j = 0;
          keyMap += key[j];
          j++;
        }
      }
    }
  cout<< msg << endl<< keyMap << endl;
  message = msg;
  mappedkey = keyMap;
}

int table[26][26];
void createVignereTable()
{
  for(int i=0; i<26; i++)
    {
      for(int j=0; j<26; j++)
        {
          int temp;
          if(i+65+j > 90)
          {
            temp = (i+65+j) - 26;
            table[i][j] = temp;
          }
          else
          {
            temp = i+65+j;
            table[i][j] = temp;
          }
        }
    }

  for(int i=0; i<26; i++)
    {
      for(int j=0; j<26; j++)
        {
          cout<< (char)table[i][j] << " ";
        }
      cout<< endl;
    }
  
}


void cipherEncryption(string message, string mappedkey)
{
  createVignereTable();
  string encryptedText = "";
  for(int i=0; i<message.length(); i++)
    {
      if(message[i] == 32 && mappedkey[i] == 32)
      {
        encryptedText += " ";
      }
      else
      {
        int x = (int)message[i] - 65;
        int y = (int)mappedkey[i] - 65;
        encryptedText += (char)table[x][y];;
          
      }
    }

  cout<< "Encrypted Text: " << encryptedText << endl;
}

int itrCount(int key, int msg)
{
  int count = 0;
  string result = "";

  for(int i=0; i<26; i++)
    {
      if(key+i > 90)
      {
        result += (char)(key+(i-26));
      }
      else
      {
        result += (char)(key+i);
      }
    }
  for(int i=0; i<result.length(); i++)
    {
      if(result[i] == msg)
      {
        break;
      }
      else
      {
        count++;
      }
    }
  return count;
}


void cipherDecryption( string message,string mappedkey)
{
  string decryptedText = "";
  for(int i=0; i<message.length(); i++)
    {
      if(message[i] == 32 && mappedkey[i] == 32)
      {
        decryptedText += " ";
      }
      else
      {
        int temp =itrCount((int)message[i], (int)mappedkey[i]);
        decryptedText +=(char)(65+temp);
      }
    }
  cout<< "Decrypted Text: " << decryptedText << endl;
}




int main() 
{
  cout<<"Plain Text and Key can only be Alphabetic"<<endl;
  
  int choice;
  
  cout<<"1. Encrypt"<<endl << "2. Decrypt"<<endl<<"Enter: ";
  cin>>choice;
  cin.ignore();
  
  if(choice == 1)
  {
    cout<<"Encryption"<<endl;
    messageAndKey();
    cipherEncryption(message, mappedkey);
  }
 
  else if (choice == 2)
  {
    cout<<"Decryption"<<endl;
    messageAndKey();
    cipherDecryption(message, mappedkey);
  }

  else
  {
    cout<<"Invalid Input"<<endl;
  }
  return 0;
    
}

/*#Output
Plain Text and Key can only be Alphabetic
1. Encrypt
2. Decrypt
Enter: 1
Encryption
Enter the Plain text: Party on the Block at Seven

Enter the Key: White Cheddar Cheese

PARTY ON THE BLOCK AT SEVEN
WHITE  C HED DAR C HE ESEWH
A B C D E F G H I J K L M N O P Q R S T U V W X Y Z 
B C D E F G H I J K L M N O P Q R S T U V W X Y Z A 
C D E F G H I J K L M N O P Q R S T U V W X Y Z A B 
D E F G H I J K L M N O P Q R S T U V W X Y Z A B C 
E F G H I J K L M N O P Q R S T U V W X Y Z A B C D 
F G H I J K L M N O P Q R S T U V W X Y Z A B C D E 
G H I J K L M N O P Q R S T U V W X Y Z A B C D E F 
H I J K L M N O P Q R S T U V W X Y Z A B C D E F G 
I J K L M N O P Q R S T U V W X Y Z A B C D E F G H 
J K L M N O P Q R S T U V W X Y Z A B C D E F G H I 
K L M N O P Q R S T U V W X Y Z A B C D E F G H I J 
L M N O P Q R S T U V W X Y Z A B C D E F G H I J K 
M N O P Q R S T U V W X Y Z A B C D E F G H I J K L 
N O P Q R S T U V W X Y Z A B C D E F G H I J K L M 
O P Q R S T U V W X Y Z A B C D E F G H I J K L M N 
P Q R S T U V W X Y Z A B C D E F G H I J K L M N O 
Q R S T U V W X Y Z A B C D E F G H I J K L M N O P 
R S T U V W X Y Z A B C D E F G H I J K L M N O P Q 
S T U V W X Y Z A B C D E F G H I J K L M N O P Q R 
T U V W X Y Z A B C D E F G H I J K L M N O P Q R S 
U V W X Y Z A B C D E F G H I J K L M N O P Q R S T 
V W X Y Z A B C D E F G H I J K L M N O P Q R S T U 
W X Y Z A B C D E F G H I J K L M N O P Q R S T U V 
X Y Z A B C D E F G H I J K L M N O P Q R S T U V W 
Y Z A B C D E F G H I J K L M N O P Q R S T U V W X 
Z A B C D E F G H I J K L M N O P Q R S T U V W X Y 
Encrypted Text: LHZMC FP ALH ELFTM HX WWZAU
*/
