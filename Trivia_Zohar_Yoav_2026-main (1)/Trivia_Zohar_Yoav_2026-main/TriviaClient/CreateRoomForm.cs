using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace TriviaClient
{
    public partial class CreateRoomForm : Form
    {
        private Communicator _communicator;
        public bool RoomCreated { get; private set; } = false;
        public CreateRoomForm(Communicator communicator)
        {
            InitializeComponent();
            _communicator = communicator;
        }

        private void btnCreate_Click(object sender, EventArgs e)
        {
            if (string.IsNullOrWhiteSpace(txtRoomName.Text))
            {
                MessageBox.Show("Please enter a room name.", "Missing Info");
                return;
            }
            if (!int.TryParse(txtMaxPlayers.Text, out int maxPlayers) ||
                !int.TryParse(txtQuestionCount.Text, out int questionCount) ||
                !int.TryParse(txtAnswerTimeout.Text, out int answerTimeout))
            {
                MessageBox.Show("Please enter valid numbers.", "Invalid Input");
                return;
            }
            try
            {
                byte[] request = Serializer.SerializeCreateRoom(
                    txtRoomName.Text, maxPlayers, questionCount, answerTimeout);
                _communicator.SendRequest(request);
                byte[] response = _communicator.ReceiveResponse();
                var result = Deserializer.DeserializeCreateRoom(response);

                if (result.status == 1)
                {
                    RoomCreated = true;
                    JoinRoomForm lobby = new JoinRoomForm(
                        _communicator,
                        result.roomId,
                        questionCount,
                        answerTimeout
                    );
                    this.Hide();
                    lobby.ShowDialog();
                    this.Close();
                }
                else
                {
                    MessageBox.Show("Failed to create room.", "Error");
                }
            }
            catch (Exception ex)
            {
                MessageBox.Show("Error: " + ex.Message);
            }
        }

        private void btnBack_Click(object sender, EventArgs e)
        {
            this.Close();
        }
    }
}
