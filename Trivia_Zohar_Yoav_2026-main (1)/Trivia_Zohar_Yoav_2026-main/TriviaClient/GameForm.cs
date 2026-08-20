using System;
using System.Collections.Generic;
using System.Drawing;
using System.Windows.Forms;

namespace TriviaClient
{
    public partial class GameForm : Form
    {
        private Communicator _communicator;
        private int _totalQuestions;
        private int _questionsAnswered = 0;
        private int _correctAnswers = 0;
        private int _timePerQuestion;
        private int _timeLeft;
        private bool _answered = false;
        private System.Windows.Forms.Timer _countdownTimer;
        private System.Windows.Forms.Timer _pollTimer;

        public GameForm(Communicator communicator, int totalQuestions, int timePerQuestion)
        {
            InitializeComponent();
            _communicator = communicator;
            _totalQuestions = totalQuestions;
            _timePerQuestion = timePerQuestion;

            _countdownTimer = new System.Windows.Forms.Timer();
            _countdownTimer.Interval = 1000;
            _countdownTimer.Tick += CountdownTimer_Tick;

            _pollTimer = new System.Windows.Forms.Timer();
            _pollTimer.Interval = 2000;
            _pollTimer.Tick += PollTimer_Tick;

            this.Shown += (s, e) => LoadNextQuestion();
            this.FormClosing += (s, e) => { _countdownTimer.Stop(); _pollTimer.Stop(); };
        }

        private void LoadNextQuestion()
        {
            _answered = false;
            try
            {
                _communicator.SendRequest(Serializer.SerializeGetQuestion());
                byte[] response = _communicator.ReceiveResponse();
                var result = Deserializer.DeserializeGetQuestion(response);

                if (result.status == 1)
                {
                    lblQuestion.Text = result.question;

                    var buttons = new[] { btnAnswer0, btnAnswer1, btnAnswer2, btnAnswer3 };
                    int i = 0;
                    foreach (var kvp in result.answers)
                    {
                        if (i < 4)
                        {
                            buttons[i].Text = kvp.Value;
                            buttons[i].Tag = int.Parse(kvp.Key);
                            buttons[i].Enabled = true;
                            buttons[i].BackColor = SystemColors.Control;
                        }
                        i++;
                    }

                    lblQuestionsLeft.Text = "Questions left: " + (_totalQuestions - _questionsAnswered);
                    lblCorrectAnswers.Text = "Correct: " + _correctAnswers;

                    _timeLeft = _timePerQuestion;
                    lblTimer.Text = "Time: " + _timeLeft;
                    _countdownTimer.Start();
                }
                else
                {
                    SetButtonsEnabled(false);
                    _countdownTimer.Stop();
                    lblQuestion.Text = "Waiting for other players...";
                    lblTimer.Text = "";
                    _pollTimer.Start();
                }
            }
            catch (Exception ex)
            {
                MessageBox.Show("Error: " + ex.Message);
            }
        }

        private void CountdownTimer_Tick(object sender, EventArgs e)
        {
            _timeLeft--;
            lblTimer.Text = "Time: " + _timeLeft;
            if (_timeLeft <= 0)
            {
                _countdownTimer.Stop();
                SubmitAnswer(999); 
            }
        }
        private bool _isProcessing = false;
        private void PollTimer_Tick(object sender, EventArgs e)
        {
            if (_isProcessing) return;
            _isProcessing = true;

            try
            {
                _communicator.SendRequest(Serializer.SerializeGetGameResults());
                byte[] response = _communicator.ReceiveResponse();
                var result = Deserializer.DeserializeGetGameResults(response);

                if (result.status == 1)
                {
                    _pollTimer.Stop();
                    _pollTimer.Dispose();
                    _countdownTimer.Stop();
                    _countdownTimer.Dispose();

                    GameResultsForm resultsForm = new GameResultsForm(result.results, _communicator);
                    resultsForm.Show();
                    this.Close(); 
                }
            }
            catch { }
            finally { _isProcessing = false; }
        }

        private void SubmitAnswer(int answerId)
        {
            if (_answered) return;
            _answered = true;
            _countdownTimer.Stop();
            SetButtonsEnabled(false);

            try
            {
                _communicator.SendRequest(Serializer.SerializeSubmitAnswer(answerId));
                byte[] response = _communicator.ReceiveResponse();
                var result = Deserializer.DeserializeSubmitAnswer(response);

                _questionsAnswered++;
                if (answerId == result.correctAnswerId)
                    _correctAnswers++;
                var buttons = new[] { btnAnswer0, btnAnswer1, btnAnswer2, btnAnswer3 };
                foreach (var btn in buttons)
                {
                    if (btn.Tag != null && (int)btn.Tag == result.correctAnswerId)
                    {
                        btn.BackColor = Color.LightGreen; 
                    }
                    else if (btn.Tag != null && (int)btn.Tag == answerId && answerId != 999)
                    {
                        btn.BackColor = Color.LightCoral; 
                    }
                }
                var delay = new System.Windows.Forms.Timer();
                delay.Interval = 1000;
                delay.Tick += (s, ev) => { delay.Stop(); LoadNextQuestion(); };
                delay.Start();
            }
            catch (Exception ex)
            {
                MessageBox.Show("Error: " + ex.Message);
            }
        }

        private void SetButtonsEnabled(bool enabled)
        {
            btnAnswer0.Enabled = enabled;
            btnAnswer1.Enabled = enabled;
            btnAnswer2.Enabled = enabled;
            btnAnswer3.Enabled = enabled;
        }
        private void btnAnswer0_Click(object sender, EventArgs e)
        {
            if (btnAnswer0.Tag != null) SubmitAnswer((int)btnAnswer0.Tag);
        }

        private void btnAnswer1_Click(object sender, EventArgs e)
        {
            if (btnAnswer1.Tag != null) SubmitAnswer((int)btnAnswer1.Tag);
        }

        private void btnAnswer2_Click(object sender, EventArgs e)
        {
            if (btnAnswer2.Tag != null) SubmitAnswer((int)btnAnswer2.Tag);
        }

        private void btnAnswer3_Click(object sender, EventArgs e)
        {
            if (btnAnswer3.Tag != null) SubmitAnswer((int)btnAnswer3.Tag);
        }
    }
}