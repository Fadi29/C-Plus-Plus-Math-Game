#include <iostream>
using namespace std;

enum enQuestionLevel{Easy = 1, Med = 2, Hard = 3, MixQues = 4};

enum enOperationType{Add = 1, Sub = 2, Mul = 3, Div = 4, MixOpera = 5};

enum enRightWrong {Right = 1, Wrong = 2};

struct stGameDetails
{
    short QuestionsNumber;
    enQuestionLevel QuestionLevel;
    enOperationType OperationType;  
    short NumberOfRightAnswers;
};


struct stRangeOfNumbers
{
    short Number1;
    short Number2;
};
int ReadPositiveNumber(string Message)
{
    int Number;
    do
    {
        cout << Message;
        cin >> Number;
    } while (Number <= 0);
    return Number;
}

enQuestionLevel QuestionsLevel()
{
    short Level;
    do
    {
        cout << "Enter Questions Level [1] Easy, [2] Med, [3] Hard, [4] Mix ? ";
        cin >> Level;
    } while (Level < 1 || Level > 4);

    return enQuestionLevel(Level);
}

enOperationType OperationType()
{
    short Type;
    do
    {
        cout << "Enter Operation Type [1] Add, [2] Sub, [3] Mul, [4] Div, [5] Mix ? ";
        cin >> Type;
    } while (Type < 1 || Type > 5);

    return enOperationType(Type);
}

int GetRandomNumber(int From, int To)
{
    int RandomNum = rand() % (To - From + 1) + From;
    return RandomNum;
}

string OperationSigns(enOperationType Type)
{
    if (Type == enOperationType::MixOpera)
    {
        return "Mix";
    }
    string Sign[4] = {"+", "-", "*", "/"};
    return Sign[short(Type) - 1];
}

string OperationLevel(enQuestionLevel QuestionLevel)
{
    string Level[4] = { "Easy", "Medium", "Hard", "Mix" };
    return Level[short(QuestionLevel) - 1];
}

stRangeOfNumbers MathLevel(enQuestionLevel MathLevel)
{
    stRangeOfNumbers Range;

    if (enQuestionLevel::MixQues == MathLevel)
    {
        MathLevel = enQuestionLevel(GetRandomNumber(1, 3));
    }

    switch (MathLevel)
    {
    case enQuestionLevel::Easy:
        Range.Number1 = 1;
        Range.Number2 = 10;
        return Range;
    case enQuestionLevel::Med: // لا يحتاج لاقواس الا اذا عرفت متغير جديد في داخل الكاس
        Range.Number1 = 10;
        Range.Number2 = 50;
        return Range;
    case enQuestionLevel::Hard:
        Range.Number1 = 50;
        Range.Number2 = 100;
        return Range;
    }
          
}

enOperationType MixedCase()
{
    return enOperationType(GetRandomNumber(1, 4));
}

short Sum(enOperationType Type, short Number1, short Number2)
{
    if (Type == enOperationType::Div && Number2 == 0)
    {
        Number2 = 1;
    }

    switch (Type)
    {
    case enOperationType::Add:
        return Number1 + Number2;
    case enOperationType::Sub:
        return Number1 - Number2;
    case enOperationType::Mul:
        return Number1 * Number2;
    case enOperationType::Div:
        return Number1 / Number2;
    }
      
}

enRightWrong validateAnswer(short ReadAnswer, short RealAnswer)
{
    if (ReadAnswer == RealAnswer)
    {
        system("color 2F");
        cout << "Right Answer :-)\n\n";
        return enRightWrong::Right;
    }
   
   system("color 4F");
   cout << "Wrong Answer :-(\n";
   cout << "The right answer is: " << RealAnswer << "\n";
   return enRightWrong::Wrong;
  
}

void MathQuestions(enOperationType OperationType, short Number1, short Number2, short &NumberOfRightAnswers)
{
    short RealAnswer, ReadAnswer;
    enRightWrong CheckAnswer;
    cout << Number1 << '\n';
    cout << Number2 << ' ' << OperationSigns(OperationType) << '\n';
    cout << "_____________\n";
    cin >> ReadAnswer;
    RealAnswer = Sum(OperationType, Number1, Number2);   
    CheckAnswer = validateAnswer(ReadAnswer, RealAnswer);
    
    if (CheckAnswer == enRightWrong::Right)
        NumberOfRightAnswers++;
}

void MathGameStarts(short NumberOfQuestions, enQuestionLevel Level, enOperationType OperationType, short &NumberOfRightAnswers)
{
    short Number1 = 0;
    short Number2 = 0;
    NumberOfRightAnswers = 0;
    for (int i = 1; i <= NumberOfQuestions; i++)
    {       
        cout << "\n\nQuestion [" << i << '/' << NumberOfQuestions << "]\n\n";
        stRangeOfNumbers LevelOfQuestions = MathLevel(Level);
        
        Number1 = GetRandomNumber(LevelOfQuestions.Number1, LevelOfQuestions.Number2);
        Number2 = GetRandomNumber(LevelOfQuestions.Number1, LevelOfQuestions.Number2);
        if (OperationType == enOperationType::MixOpera)
        {
            MathQuestions(MixedCase(), Number1, Number2, NumberOfRightAnswers);
        }
        else
        {
            MathQuestions(OperationType, Number1, Number2, NumberOfRightAnswers);
        }
        
    }

}
void TitleOfTable(short NumberQuestions, short NumberOfRightAnswers)
{
    cout << "\n_______________________________\n\n";
    cout << "  Final Results is ";
    if (NumberOfRightAnswers >= NumberQuestions - NumberOfRightAnswers)
    {
        cout <<"Pass :-)\n";
    }
    else
    {
        cout << "Fail :-(\n";
    }
    cout << "_______________________________\n\n";
}

void ResultsTable(stGameDetails Results)
{
    TitleOfTable(Results.QuestionsNumber, Results.NumberOfRightAnswers);
    cout << "Number of Questions: " << Results.QuestionsNumber << endl;
    cout << "Questions Level    : " << OperationLevel(Results.QuestionLevel) <<  '\n';
    cout << "Optype             : " << OperationSigns(Results.OperationType) << '\n';
    cout << "Number of Right Answers: " << Results.NumberOfRightAnswers <<'\n';
    cout << "Number of Wrong Answers: " << Results.QuestionsNumber - Results.NumberOfRightAnswers << '\n';

}
void MathGame()
{
    stGameDetails Game;
    char PlayAgain = 'Y';
    do
    {    
        system("cls");
        system("color 0F");
     Game.QuestionsNumber = ReadPositiveNumber("How Many Questions do you want to answer ? ");
     Game.QuestionLevel = QuestionsLevel();
     Game.OperationType = OperationType();
     Game.NumberOfRightAnswers = 0;    
    
    
        MathGameStarts(Game.QuestionsNumber, Game.QuestionLevel, Game.OperationType, Game.NumberOfRightAnswers);
        ResultsTable(Game);
        cout << "\nDo you want to play again? Y/N? ";
        cin >> PlayAgain;
        
    } while (PlayAgain == 'Y' || PlayAgain == 'y');

}
int main()
{
    srand((unsigned)time(NULL));

    MathGame();

    // GG
}
