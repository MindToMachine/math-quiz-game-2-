#include<iostream>
#include<cstdlib>

using namespace std;
enum enQuestionLevel { EasyLevel = 1, MedLevel = 2, HardLevel = 3, Mix = 4 };
enum enOperationType { Add = 1, Sub = 2, Mult = 3, Div = 4, MixOp = 5 };
string GetOpTypeSymbol(enOperationType OpType) {
	switch (OpType) {
	case enOperationType::Add:
		return "+";
	case enOperationType::Sub:
		return "-";
	case enOperationType::Mult:
		return "*";
	case enOperationType::Div:
		return "/";
	default:
		return "Mix";
	}
}
string GetQuestinLevelText(enQuestionLevel QuestionLevel) {
	string ArrQuestionLevelText[4] = { "Easy","Med","Hard","Mix" };
	return ArrQuestionLevelText[QuestionLevel - 1];	
}
void SetScreenColor(bool Right) {
	if (Right) {
		system("color 2f");
	}
	else {
		system("color 4f");
		cout << "\a";
	}
}
int RandomNumber(int From, int To) {
	return rand() % (To - From + 1) + From;
}
short ReadHowManyQuestion() {
	short HowManyQuestion = 0;
	do {
		cout << " How many Question do you want to answer ? ";
		cin >> HowManyQuestion;

	} while (HowManyQuestion < 1 || HowManyQuestion > 20);
	return HowManyQuestion;
}
enQuestionLevel ReadQuestionLevel(){
	short QuestionLevel = 0;
	do {
		cout << " Enter Question Level [1] Easy, [2] Med, [3] Hard, [4] Mix ?";
		cin >> QuestionLevel;

	} while (QuestionLevel < 1 || QuestionLevel>4);
	return (enQuestionLevel)QuestionLevel;

}
enOperationType ReadOpType() {
	short OpType = 0;
	do {
		cout << " Enter Operation Type [1] Add, [2] Sub, [3] Mult, [4] Div, [5] Mix ? ";
		cin >> OpType;

	} while (OpType < 1 || OpType>5);
	return (enOperationType)OpType;
}
struct stQuestion {
	int Number1;
	int Number2;
	enQuestionLevel QuestionsLevel;
	enOperationType OperationType;
	int CorrectAnswer = 0;
	int PlayerAnswer = 0;
	bool AnswerResult = false;
};
struct StQuizz {
	stQuestion QuestionLiset[100];
	short NumberOfQuestion;
	enQuestionLevel QuestionsLevel;
	enOperationType OpType;
	short NumberOfWrongAnswers = 0;
	short NumberOfRightAnswers = 0;
	bool IsPass = false;
};
int SimpleCalculator(int Number1, int Number2, enOperationType OpType) {
	switch (OpType) {
	case enOperationType::Add:
		return Number1 + Number2;
	case enOperationType::Sub:
		return Number1 - Number2;
	case enOperationType::Mult:
		return Number1 * Number2;
	case enOperationType::Div:
		return Number1 / Number2;
	default:
		return Number1 + Number2;
	}

}
stQuestion GenerateQuestion(enQuestionLevel QuestionLevel, enOperationType OpType) {
	stQuestion Question;
	if (QuestionLevel == enQuestionLevel::Mix) {
		QuestionLevel = (enQuestionLevel)RandomNumber(1, 3);
	}
	if (OpType == enOperationType::MixOp) {
		OpType = (enOperationType)RandomNumber(1, 4);
	}
	Question.OperationType = OpType;

	switch (QuestionLevel)
	{
	case enQuestionLevel::EasyLevel:
		Question.Number1 = RandomNumber(1, 10);
		Question.Number2 = RandomNumber(1, 10);
		Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OperationType);
		Question.QuestionsLevel = QuestionLevel;
		return Question;
	case enQuestionLevel::MedLevel:
		Question.Number1 = RandomNumber(10, 50);
		Question.Number2 = RandomNumber(10, 50);
		Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OperationType);
		Question.QuestionsLevel = QuestionLevel;
		return Question;
	case enQuestionLevel::HardLevel:
		Question.Number1 = RandomNumber(50, 100);
		Question.Number2 = RandomNumber(50, 100);
		Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OperationType);
		Question.QuestionsLevel = QuestionLevel;
		return Question;
	}
	return Question;
}
void GenerateQuizzQuestions(StQuizz& Quizz) {
	for (short Question = 0; Question < Quizz.NumberOfQuestion; Question++) {
		Quizz.QuestionLiset[Question] = GenerateQuestion(Quizz.QuestionsLevel, Quizz.OpType);
		
	}

}
void PrintTheQuestion(StQuizz& Quizz, short QuestionNumber) {
	cout << "\n";
	cout << " Question [" << QuestionNumber +1 << "/" << Quizz.NumberOfQuestion << " ] \n\n";
	cout << Quizz.QuestionLiset[QuestionNumber].Number1 << endl;
	cout << Quizz.QuestionLiset[QuestionNumber].Number2 << " ";
	cout << GetOpTypeSymbol(Quizz.QuestionLiset[QuestionNumber].OperationType);
	cout << "\n_____________" << endl;
}
int ReadQuestionAnswer() {
	int Answer = 0;
	cin >> Answer;
	return Answer;
}
void CoreectTheQuestionAnswer(StQuizz& Quizz, short QuestionNumber) {
	if (Quizz.QuestionLiset[QuestionNumber].PlayerAnswer != Quizz.QuestionLiset[QuestionNumber].CorrectAnswer) {
		Quizz.QuestionLiset[QuestionNumber].AnswerResult = false;
		Quizz.NumberOfWrongAnswers++;

		cout << " Wrong Answer :-(\n";
		cout << " The Right Answer Is :";
		cout << Quizz.QuestionLiset[QuestionNumber].CorrectAnswer << endl;

	}
	else
	{
		Quizz.QuestionLiset[QuestionNumber].AnswerResult = true;
		cout << " Right Answer :-)\n";
		Quizz.NumberOfRightAnswers++;
	}
	cout << endl;
	SetScreenColor(Quizz.QuestionLiset[QuestionNumber].AnswerResult);
}
void AskAndCorrectQuestionListAnswer(StQuizz& Quizz) {
	for (short QuestionNumber = 0; QuestionNumber < Quizz.NumberOfQuestion; QuestionNumber++) {
		
		PrintTheQuestion(Quizz, QuestionNumber);
		Quizz.QuestionLiset[QuestionNumber].PlayerAnswer = ReadQuestionAnswer();
		CoreectTheQuestionAnswer(Quizz, QuestionNumber);
	}
	Quizz.IsPass = (Quizz.NumberOfRightAnswers >= Quizz.NumberOfWrongAnswers);
}
string GetFinalResultText(bool Pass) {
	if (Pass)
		return " Pass :-)";
	else
		return " Fail :-(";
		
}
void PrintQuizzResult(StQuizz Quizz) {
	cout << "\n";
	cout << "________________________________\n\n";
	cout << " Final Result is : " << GetFinalResultText(Quizz.IsPass);
	cout << "\n________________________________\n\n";

	cout << " Number Of Question : " << Quizz.NumberOfQuestion << endl;
	cout << " Question Level : " << GetQuestinLevelText(Quizz.QuestionsLevel) << endl;
	cout << " Operation Type : " << GetOpTypeSymbol(Quizz.OpType) << endl;
	cout << " Number Of Right Answer : " << Quizz.NumberOfRightAnswers << endl;
	cout << " Number Of Wrong Answer : " << Quizz.NumberOfWrongAnswers << endl;
	cout << "________________________________\n";


}
void PlayMathGame() {
	StQuizz Quizz;
	Quizz.NumberOfQuestion = ReadHowManyQuestion();
	Quizz.QuestionsLevel = ReadQuestionLevel();
	Quizz.OpType = ReadOpType();

	GenerateQuizzQuestions(Quizz);
	AskAndCorrectQuestionListAnswer(Quizz);
	PrintQuizzResult(Quizz);
}
void ResetScreen() {
	system("cls");
	system("color 0f");
}
void StartGame() {
	char PlayAgain = 'Y';
	do {
		ResetScreen();
		PlayMathGame();




		cout << endl << " Do you want play again? Y/N?";
		cin >> PlayAgain;

	} while (PlayAgain == 'Y' || PlayAgain == 'y');
}
int main() {
	srand((unsigned)time(NULL));
	StartGame();
	return 0;
}