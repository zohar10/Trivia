#include "Question.h"

/*
 * Constructor for Question
 * input: string question, vector<string> possibleAnswers, int correctAnswerId
 * output: none
 */
Question::Question(std::string question, std::vector<std::string> possibleAnswers, int correctAnswerId)
{
    m_question = question;
    m_possibleAnswers = possibleAnswers;
    m_correctAnswerId = correctAnswerId;
}

/*
 * Returns the text of the question
 * input: none
 * output: std::string
 */
std::string Question::getQuestion() const
{
    return m_question;
}

/*
 * Returns the vector of possible answers
 * input: none
 * output: std::vector<std::string>
 */
std::vector<std::string> Question::getPossibleAnswers() const
{
    return m_possibleAnswers;
}

/*
 * Returns the index of the correct answer
 * input: none
 * output: int
 */
int Question::getCorrectAnswerId() const
{
    return m_correctAnswerId;
}