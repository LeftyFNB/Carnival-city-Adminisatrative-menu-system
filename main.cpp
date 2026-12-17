#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <cctype>//tolower(character, toupper(char)
#include <cstdlib>//for exit(1),abort()
#include <iomanip>
using namespace std;
typedef string* strngP;
class Carnival_city
{
    public:
        void Menu();//a function that makes the menu
        void File_line_reader();//a function that reads the number of lines in a file
        void Number_ofMovietype();//a function that promt the user to enter a movie type name and it will tell him how many they are
                                  //the movie types
        void F_word_reader();//a function that reads the number of words in file
        void Outputfile_data();
        void TotalAmount_AllReservation();//the total of all movie reservation amount function
        void File_data();
        void First_2DigitsReplace();//a function that replaces the first two digits of the refernce
        void check_your_charcters();
        string input_file_name,Output_file_name;//the names the user has to define for a certain text file to open read and write from
        ifstream Inputfile;
        ofstream Outputfile;
        strngP *Dynamic_2DArray;//an array that is allocated data during runtime, double pointer
        void MovieType_Amount();
                void DataInto_dynamicArray();//it goes through our input file and and saves the data from that file into an array
                                     // the 2D dynamic array member variable


    private:
        int Number_ofLines;
        int Number_ofwords;
        int Char_occurence_count(char AA);//a function called within a function to count the number an occurrence of a character

};
// a public member function that displays a switch menu for administrative options
void Carnival_city::Menu()
{
    int choice = -1;

    cout << endl;
    cout << "==========================================================" << endl;
    cout << "               CARNIVAL CITY ADMIN SYSTEM                 " << endl;
    cout << "==========================================================" << endl;
    cout << "  1. Replace First 2 Digits of Reference Numbers" << endl;
    cout << "  2. Display and Save Sorted Client Data (Movie Report)" << endl;
    cout << "  3. Count Specific Movie Type Reservations" << endl;
    cout << "  4. Calculate Total Revenue by Movie Type" << endl;
    cout << "  5. Calculate Total Revenue for All Reservations" << endl;
    cout << "  6. Check Occurrence of a Character in File" << endl;
    cout << "  0. Exit System" << endl;
    cout << "==========================================================" << endl;
    cout << "Enter your choice (0-6): ";
    cin >> choice;

    // clear newline character from input stream to prevent getline skipping
    cin.ignore(1000, '\n');

    switch (choice)
    {
        case 1:
            First_2DigitsReplace();
            break;

        case 2:
            Outputfile_data();
            break;

        case 3:
            Number_ofMovietype();
            break;

        case 4:
            MovieType_Amount();
            break;

        case 5:
            TotalAmount_AllReservation();
            break;

        case 6:
            check_your_charcters();
            break;

        case 0:
            cout << endl << "Exiting Carnival City System. Goodbye!" << endl;
            exit(0); // terminate execution cleanly

        default:
            cout << endl << "Invalid choice! Please select an option between 0 and 6." << endl;
            break;
    }
}
//the following function re-arranges the data of names,surnames,refereces numberes,amount etc in desecending order
//of surnames
//the data stored in the dynamic array is used
void Carnival_city::Outputfile_data()
{
    string StringArray[7];
    string word1,word2;
    for (int pass =0;pass<Number_ofLines;pass++)
    {
        for (int i=0;i<Number_ofLines;i++)
        {
            if(i+1<Number_ofLines)
            {//two string variables are declared and initialized from the array
                word1=Dynamic_2DArray[i][0];
                word2=Dynamic_2DArray[i+1][0];
                if(word1<word2)
                {
                    for(int j=0;j<7;j++)
                    {
                        StringArray[j]=Dynamic_2DArray[i][j];
                        Dynamic_2DArray[i][j]=Dynamic_2DArray[i+1][j];
                        Dynamic_2DArray[i+1][j]=StringArray[j];
                    }
                }
            }
            else if(i+1>=Number_ofLines)

            {
                break;
            }
        }
    }
    //make the output file for movie_report.txt and all client data
    ofstream outmoviefile;
    string filenamee;
    cout<<"Enter the OUTPUT FILE NAME Movie_report.txt to write the Data to: ";
    getline(cin,filenamee,'\n');
    outmoviefile.open(filenamee);
    if(outmoviefile.is_open())
    {
        cout<<"Movie_report.txt has been created"<<endl;
    }


    for(int i=0;i<Number_ofLines;i++)
    {
        for(int j=0;j<7;j++)
        {
            if(j==4)
            {
                continue;
            }
            //Outputfile<<Dynamic_2DArray[i][j]<<'\t';
            outmoviefile<<Dynamic_2DArray[i][j]<<'\t'<<'\t';//write to the file movie_report.txt
        }
        cout<<endl;

    }
    cout<<endl<<"The data writing was successful";
}
//this function calculates the the total amount made for the movies rerservations
void Carnival_city::TotalAmount_AllReservation()
{
    //self explanatory
    string word;
    int total=0;
    for(int i =0;i<Number_ofLines;i++)
    {
        word=Dynamic_2DArray[i][5];//initialize the amount that is in string form inside of the array to the variable word
        total=total+stoi(word);//convert (word) string into integer using stoi
    }
    cout<<endl<<"The Total Amount for the movie Reservation is: R"<<total;
}
void Make_ToLowerCase(string & word)//a function that makes any word into a lower case word
{
    //this function is called multiple times within the members functions
    //used for comaparisons sake, when the user enter an allcap word or word that has both caps and lowercase this function nutrilizes that
    //by using tranform and the to tolower function
    transform(word.begin(),word.end(),word.begin(),::tolower);
}
void Carnival_city::MovieType_Amount()
{
    //a user choses a movie type then the function responds with the total amount of reservation for that movie type
    string word,word2,number,extra_word;
    int numberword=0;
    cout<<endl<<"Enter the Movie type to check to the total amount that it was booked by for clieants"
    <<endl<<"(Horror, Action, Animation): ";
    getline(cin,word,'\n');//user enters the name of the movie type
    word2=word;//it i transfered to another variable and is made to lower case
    Make_ToLowerCase(word2);//a call to a function that makes a word into lower case latters

    for(int i=0;i<Number_ofLines;i++)//iterate by the number of lines
    {
        extra_word=Dynamic_2DArray[i][3];
        Make_ToLowerCase(extra_word);//the string word in that indexed array is made into lowercase
        if(word2==extra_word)
        {
            number=Dynamic_2DArray[i][5];//the word in this array position is converted to an integer
            numberword=numberword+stoi(number);//stoi converts the letters that look like numbers to actual numbers
        }
    }
    cout<<"The total reservation amount for the movie type "<<word<<" is: R"<<numberword;
}
void Carnival_city::Number_ofMovietype()
{
    Inputfile.clear(); // Resets the "end of file" error flag
    Inputfile.seekg(0); // Moves the reading cursor back to character 0 (the top)
    char y_n='y';//condition for the while loop
    string MovieType,MovieType2, arrayname;//the variables for the user input
    int counter=0;//this will count how many times movie type appears
    cout<<endl<<"This function counts the number of specific Movie types in the client data file"
        <<endl<<"Enter the Movie type you want to check(Horror, Animation, Action):  ";
    while(tolower(y_n)=='y')//use a while loop to also prompt the user if they want to check again
    {
        getline(cin,MovieType,'\n');//user inputs movie type name
        MovieType2=MovieType;//second variable
        Make_ToLowerCase(MovieType2);
        for(int i=0;i<Number_ofLines;i++)
        {
            arrayname=Dynamic_2DArray[i][3];
            Make_ToLowerCase(arrayname);
            if(MovieType2==arrayname)
            {
                counter=counter+1;//initialize the number for every match until end of file
            }
        }
        cout<<"The number for "<<MovieType<<" appears: "<<counter<<" times!"
        <<endl<<"Do you wish to check again? (Y/N)?  ";cin>>y_n;

        if (towlower(y_n)=='n')
        {
            cout<<endl<<"program for number of Movie types ends!";
            break;
            }
        cout<<"Enter the Movie type you want to check(Horror, Animation, Action):  ";
    }
}
//a private member function that counts how many characters of the character the user choose
//are there in the a a file
int Carnival_city::Char_occurence_count(char AA)
{
    Inputfile.clear(); // Resets the "end of file" error flag
    Inputfile.seekg(0); // Moves the reading cursor back to character 0 (the top)
    char random_char_fromText;//a variable that only appears in this function
    int counting=0;
    while(Inputfile>>random_char_fromText)//every character in the file is input into the char variable random.
    {
        if(tolower(random_char_fromText)==tolower(AA))
        {
            counting++;
        }
    }
    return counting;
}
void Carnival_city::DataInto_dynamicArray()
{
    string word;
    Dynamic_2DArray= new string*[Number_ofLines] /*these are coloum number*/;//make our rows which is number of lines with the double pointer

    for(int k=0;k<Number_ofLines;k++)
    {
        Dynamic_2DArray[k]=new string[7];
    }
    //using for loop to enter our columns and initialize data into our 2D dynamic array
    for(int i=0;i<Number_ofLines;i++)
    {
        for(int j=0;j<7;j++)//7 is the number of coloum(name, surname, ticket_no .etc)
        {
            if(j<6)
            {
                getline(Inputfile,Dynamic_2DArray[i][j],',');//words are separated by commas
                if(j==0)//remove the comma from every word of a new line
                {
                    word=Dynamic_2DArray[i][j];//initialize a string and transform it and put back to the array
                    Dynamic_2DArray[i][j]=word;
                }
                else
                {
                    word=Dynamic_2DArray[i][j];//initialize a string and transform it and put back to the array
                    word.erase(0,1);
                    Dynamic_2DArray[i][j]=word;
                }

            }
            else if(j>=6)
            {
                getline(Inputfile,Dynamic_2DArray[i][j],'\n'); //the last term there is no comma so we put a new line promt
                // remove the space that appears before a reference number at the last coloumn of every line, stored in the array
                word=Dynamic_2DArray[i][j];
                word.erase(0,1);
                Dynamic_2DArray[i][j];
            }
        }

    }

}
void Carnival_city::First_2DigitsReplace()
{
    Inputfile.clear(); // Resets the "end of file" error flag
    Inputfile.seekg(0); // Moves the reading cursor back to character 0 (the top)
    char choice;
    string word;//this function variable temporarily stores a word from the arra
                //and then changes are made to the word(the reference)
                //then its added back into the arrray as a new reference
    char letter1,letter2;//the digits that are going to be in the first 2 digits
    cout<<endl<<"This function replaces the first two digits of all the reference"<<endl;
    cout<<"Continue? (Y/N): ";cin>>choice;// does the user what to replace every first two digits for the client data
    if(tolower(choice)=='n'||tolower(choice)!='y')
    {
        cout<<endl<<"Closing function."<<endl;
        return;//close the continuation of this function without killing the whole running of the program
    }
    DataInto_dynamicArray();
    Inputfile.clear(); // Resets the "end of file" error flag
    Inputfile.seekg(0); // Moves the reading cursor back to character 0 (the top)
    //call the function that has the array, that has the data information on the references
    //in a for loop
    cout<<"Enter the 1st and the 2nd Digit: ";
    cin>>letter1>>letter2;
    cout<<endl;
    for(int i=0;i<Number_ofLines;i++)//every reference will be changed for every client
    {
        cout<<Dynamic_2DArray[i][6]<<" reference is changed to ";
        word=Dynamic_2DArray[i][6];
        word[1]=letter1;//replace the 1st digit
        word[2]=letter2;//replace the second digit
        Dynamic_2DArray[i][6]=word;//the two digits have been replaced
        cout<<Dynamic_2DArray[i][6]<< " reference"<<endl;
    }

}
//the function used to prompt the user to check the number of occurance of a character he chooses
void Carnival_city::check_your_charcters()
{
    Inputfile.clear(); // Resets the "end of file" error flag
    Inputfile.seekg(0); // Moves the reading cursor back to character 0 (the top)
    //two random characters variable are made, ]one that will use to check condition
    //and the other store the character of the user.
    char RandomChar;
    char Y_N = 'y';//a character for the condition of the while loop that the user
                   // needs to agree, or disagree whether to continue to keep checking for a character of their choic
    while(tolower(Y_N)=='y')//
    {
        cout<<endl<<"Enter the character you wish to check for: ";
        cin>>RandomChar;
        // call for the private member function that checks the number character occurance and returns an integers number
        cout<<"The character you choose: "<<RandomChar<<" Appeared "<< Char_occurence_count(RandomChar)
            <<" Times";
        cout<<endl<<"Would you like continue and check for another Character (Y/N)? ";
        cin>>Y_N;
        if(tolower(Y_N)=='n')
        {
            break;
        }
    }
}
void Carnival_city::File_data()//a function to prompt the user to enter the right name of the input and outputfile
{
    cout<<"Enter the input file name to collect the data from: ";
    cin>>input_file_name;
    while(input_file_name!="clients_info.dat") // keep prompting the user to input the right inputfile name
    {
        if(input_file_name!="clients_info.dat")
        {
            cout<<"incorrect input file name to use for client data"<<endl<<"try again:(hint clients_info.dat.. ";
        }
        cin>>input_file_name;
    }

    Inputfile.open(input_file_name);


    if(!Inputfile.is_open())
    {
        cout<<endl<<"The inputfile is not open, please check your Dat files correctly";
        exit(1);
    }
    else
    {
        cout<<endl<<"file succesfully opened";
    }
}
void Carnival_city::File_line_reader()
{
    Inputfile.clear(); // Resets the "end of file" error flag
    Inputfile.seekg(0); // Moves the reading cursor back to character 0 (the top)
    //make a variable that will that will input sentence from a file using while loop
    //initialize the member variable for the number of lines with Number_ofLines = Number_ofLines +1
    string sentence;Number_ofLines=0;
    while(getline(Inputfile,sentence,'\n'))
    {
        Number_ofLines++;
    }
}
void Carnival_city::F_word_reader()
{
    Inputfile.clear(); // Resets the "end of file" error flag
    Inputfile.seekg(0); // Moves the reading cursor back to character 0 (the top)
    //use while loop to input words from client_data file into a random variable
    //and initialize member variable number_ofwords
    string words;
    Number_ofwords=0;
    while(Inputfile>>words)
    {
        Number_ofwords++;
    }
}

int main()
{
    Carnival_city Options;

    // 1. Initial file setup and line count initialization
    // Sequential initialization
    Options.File_data();                // 1. Open file
    Options.File_line_reader();         // 2. Count lines (needed for array sizing)
    Options.DataInto_dynamicArray();    // 3. Populate dynamic array from file

    // 2. Loop continuously to present menu choices until user exits (0)
    while (true)
    {
        Options.Menu();
    }

    return 0;
}
