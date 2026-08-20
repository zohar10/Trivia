using System;
using System.Windows.Forms;

namespace TriviaClient
{
    public partial class MainMenuForm : Form
    {
        private Communicator _communicator;
        private bool _inRoom = false;

        public MainMenuForm(Communicator communicator)
        {
            InitializeComponent();
            _communicator = communicator;
        }

        private void btnCreateRoom_Click(object sender, EventArgs e)
        {
            if (_inRoom) { MessageBox.Show("You are already in a room!"); return; }
            this.Hide();
            CreateRoomForm form = new CreateRoomForm(_communicator);
            form.ShowDialog();
            _inRoom = false;
            this.Show();
        }

        private void btnJoinRoom_Click(object sender, EventArgs e)
        {
            if (_inRoom) { MessageBox.Show("You are already in a room!"); return; }
            this.Hide();
            JoinRoomForm form = new JoinRoomForm(_communicator);
            form.ShowDialog();
            _inRoom = false; 
            this.Show();
        }

        private void btnStatistics_Click(object sender, EventArgs e)
        {
            this.Hide();
            StatisticsMenuForm statsMenu = new StatisticsMenuForm(_communicator);
            statsMenu.ShowDialog();
            this.Show();
        }

        private void btnLogout_Click(object sender, EventArgs e)
        {
            try
            {
                _communicator.SendRequest(Serializer.SerializeLogout());
                _communicator.ReceiveResponse();
            }
            catch { }
            this.Close();
        }

        private void btnLogout_Click_1(object sender, EventArgs e)
        {
            try
            {
                _communicator.SendRequest(Serializer.SerializeLogout());
                _communicator.ReceiveResponse();
            }
            catch { }
            this.Close();
        }
    }
}