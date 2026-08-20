using System;
using System.Collections.Generic;
using System.Windows.Forms;

namespace TriviaClient
{
    public partial class GameResultsForm : Form
    {        private Communicator _communicator;

        public GameResultsForm(List<Deserializer.PlayerResult> results, Communicator communicator)
        {
            InitializeComponent();
            _communicator = communicator; 
            this.Shown += (s, e) => LoadResults(results);
        }
        private void LoadResults(List<Deserializer.PlayerResult> results)
        {
            dgvResults.Columns.Clear();
            dgvResults.Columns.Add("username", "Player");
            dgvResults.Columns.Add("correct", "Correct Answers");
            dgvResults.Columns.Add("wrong", "Wrong Answers");
            dgvResults.Columns.Add("avgTime", "Avg Time (sec)");
            results.Sort((a, b) => b.correctAnswerCount.CompareTo(a.correctAnswerCount));

            foreach (var r in results)
            {
                dgvResults.Rows.Add(
                    r.username,
                    r.correctAnswerCount,
                    r.wrongAnswerCount,
                    Math.Round(r.averageAnswerTime, 2)
                );
            }
            if (results.Count > 0)
                this.Text = "Results — Winner: " + results[0].username + "!";
        }
        private void btnBack_Click_1(object sender, EventArgs e)
        {
            _communicator.SendRequest(Serializer.SerializeLeaveGame());
            this.Close();
        }
    }
}