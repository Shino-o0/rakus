#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <chrono>
#include <limits>
#include <iomanip>
#include <thread>
#include <clocale>
#include <algorithm>

using namespace std;

enum class QuestionType {
    Multiplication,
    Division
};

class Question {
private:
    QuestionType type;
    int num1;
    int num2;
    int answer;

public:
    Question(QuestionType q_type, int n1, int n2) : type(q_type), num1(n1), num2(n2) {
        if (type == QuestionType::Multiplication) {
            answer = num1 * num2;
        }
        else {
            answer = num1 / num2;
        }
    }

    void displayquestion() const {
        if (type == QuestionType::Multiplication) {
            cout << num1 << " × " << num2 << " = ? ";
        }
        else {
            cout << num1 << " ÷ " << num2 << " = ? ";
        }
    }

    bool checkanswer(int userAnswer) const {
        return userAnswer == answer;
    }

    int getcorrectanswer() const {
        return answer;
    }
};

vector<Question> generatequestions(QuestionType type, int count) {
    vector<Question> questions;
    random_device rd;
    mt19937 gen(rd());

    if (type == QuestionType::Multiplication) {
        uniform_int_distribution<> distrib(1, 9);
        for (int i = 0; i < count; ++i) {
            questions.emplace_back(type, distrib(gen), distrib(gen));
        }
    }
    else {
        uniform_int_distribution<> distrib_divisor(2, 9);
        uniform_int_distribution<> distrib_answer(1, 9);

        for (int i = 0; i < count; ++i) {
            int answer = distrib_answer(gen);
            int divisor = distrib_divisor(gen);
            int dividend = answer * divisor;

            questions.emplace_back(type, dividend, divisor);
        }
    }
    return questions;
}


int main() {
    setlocale(LC_ALL, "");

    const int QUESTION_COUNT = 30;

    int mode_choice = 0;
    cout << "モードを選択してください (1: 九九, 2: 割り算, 3: ミックス): ";
    while (!(cin >> mode_choice) || (mode_choice < 1 || mode_choice > 3)) {
        cout << "1, 2, 3 のいずれかを入力してください: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    vector<Question> questions;
    string mode_name;

    if (mode_choice == 1) {
        mode_name = "九九";
        questions = generatequestions(QuestionType::Multiplication, QUESTION_COUNT);
    }
    else if (mode_choice == 2) {
        mode_name = "割り算";
        questions = generatequestions(QuestionType::Division, QUESTION_COUNT);
    }
    else {
        mode_name = "ミックス";
        int multi_count = QUESTION_COUNT / 2;
        int div_count = QUESTION_COUNT - multi_count;

        vector<Question> multi_questions = generatequestions(QuestionType::Multiplication, multi_count);
        vector<Question> div_questions = generatequestions(QuestionType::Division, div_count);

        questions.insert(questions.end(), multi_questions.begin(), multi_questions.end());
        questions.insert(questions.end(), div_questions.begin(), div_questions.end());

        random_device rd;
        mt19937 g(rd());
        shuffle(questions.begin(), questions.end(), g);
    }

    int correctCount = 0;
    int questionNumber = 1;

    cout << "\n" << mode_name << "を開始します。" << QUESTION_COUNT << "問の問題に答えてください。" << endl;

    cout << "3秒後にスタートします..." << endl;
    for (int i = 3; i > 0; --i) {
        cout << i << "..." << flush;
        this_thread::sleep_for(chrono::seconds(1));
    }
    cout << "スタート" << endl;

    auto startTime = chrono::high_resolution_clock::now();

    for (const auto& question : questions) {
        cout << "問題 " << questionNumber++ << ": ";
        question.displayquestion();

        int userAnswer;
        while (!(cin >> userAnswer)) {
            cout << "数字を入力してください: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        if (question.checkanswer(userAnswer)) {
            cout << "正解" << endl;
            correctCount++;
        }
        else {
            cout << "不正解 正しい答えは " << question.getcorrectanswer() << " です。" << endl;
        }
        cout << endl;
    }

    auto endTime = chrono::high_resolution_clock::now();

    chrono::duration<double> elapsedTime = endTime - startTime;

    cout << "結果: " << correctCount << " / " << QUESTION_COUNT << " 問正解" << endl;
    cout << fixed << setprecision(2);
    cout << "合計時間: " << elapsedTime.count() << " 秒" << endl;

    return 0;
}