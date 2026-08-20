using System;
using System.Collections.Generic;
using System.Windows.Forms;

namespace TriviaClient
{
    public partial class JoinRoomForm : Form
    {
        private Communicator _communicator;
        private List<int> _roomIds = new List<int>();
        private bool _alreadyInRoom = false;
        private bool _isAdmin = false;
        private int _totalQuestions = 10;
        private int _timePerQuestion = 20;
        private System.Windows.Forms.Timer _refreshTimer;
        private bool _isLoading = false;

        public JoinRoomForm(Communicator communicator, int roomId = -1,
                            int totalQuestions = 10, int timePerQuestion = 20)
        {
            InitializeComponent();
            _communicator = communicator;
            _totalQuestions = totalQuestions;
            _timePerQuestion = timePerQuestion;
            lblPlayers.Visible = false;
            lstPlayers.Visible = false;

            if (roomId != -1)
            {
                _isAdmin = true;
                _alreadyInRoom = true;
                btnJoin.Enabled = false;
                btnCloseRoom.Visible = true;
                btnStartGame.Visible = true;
            }
            else
            {
                btnCloseRoom.Visible = false;
                btnStartGame.Visible = false;
            }

            _refreshTimer = new System.Windows.Forms.Timer();
            _refreshTimer.Interval = 3000;
            _refreshTimer.Tick += RefreshTimer_Tick;

            if (roomId != -1)
            {
                this.Shown += (s, e) => {
                    LoadPlayersInRoom();
                    _refreshTimer.Start();
                };
            }
            else
            {
                this.Shown += (s, e) => {
                    LoadRooms();
                    _refreshTimer.Start();
                };
            }

            this.FormClosing += (s, e) => _refreshTimer.Stop();
        }

        private void RefreshTimer_Tick(object sender, EventArgs e)
        {
            if (_alreadyInRoom)
                PollRoomState();
            else
                LoadRooms();
        }

        private void PollRoomState()
        {
            try
            {
                _communicator.SendRequest(Serializer.SerializeGetRoomState());
                byte[] response = _communicator.ReceiveResponse();
                var state = Deserializer.DeserializeGetRoomState(response);

                _totalQuestions = state.answerCount;
                _timePerQuestion = state.answerTimeout;

                lstPlayers.Items.Clear();
                if (state.players != null && state.players.Count > 0)
                {
                    lstPlayers.Items.Add("(Admin) " + state.players[0]);
                    for (int i = 1; i < state.players.Count; i++)
                        lstPlayers.Items.Add(state.players[i]);
                }

                if (state.status == 0)
                {
                    _refreshTimer.Stop();
                    if (!_isAdmin)
                    {
                        try
                        {
                            _communicator.SendRequest(Serializer.SerializeLeaveRoom());
                            _communicator.ReceiveResponse();
                        }
                        catch { }
                    }
                    MessageBox.Show("Room was closed by Admin!", "Room Closed");
                    this.Close();
                    return;
                }

                if (state.hasGameBegun)
                {
                    _refreshTimer.Stop();
                    OpenGameForm();
                    return;
                }
            }
            catch { }
        }

        private void OpenGameForm()
        {
            GameForm gameForm = new GameForm(_communicator, _totalQuestions, _timePerQuestion);
            this.Hide();
            gameForm.ShowDialog();
            this.Close();
        }

        private void JoinRoomForm_Load(object sender, EventArgs e) { }

        private void LoadRooms()
        {
            if (_isLoading) return;
            _isLoading = true;
            try
            {
                _communicator.SendRequest(Serializer.SerializeGetRooms());
                byte[] response = _communicator.ReceiveResponse();
                var result = Deserializer.DeserializeGetRooms(response);

                int previousSelection = lstRooms.SelectedIndex;
                lstRooms.Items.Clear();
                _roomIds.Clear();

                if (result.rooms != null && result.rooms.Count > 0)
                {
                    for (int i = 0; i < result.rooms.Count; i++)
                    {
                        lstRooms.Items.Add(result.rooms[i]);
                        int actualId = (result.roomIds != null && i < result.roomIds.Count)
                                       ? result.roomIds[i] : i + 1;
                        _roomIds.Add(actualId);
                    }
                    if (previousSelection >= 0 && previousSelection < lstRooms.Items.Count)
                        lstRooms.SelectedIndex = previousSelection;
                }
                else
                {
                    lstRooms.Items.Add("No rooms available.");
                }
            }
            catch { }
            finally { _isLoading = false; }
        }

        private void btnJoin_Click(object sender, EventArgs e)
        {
            if (_alreadyInRoom) return;
            if (lstRooms.SelectedIndex < 0 || _roomIds.Count == 0)
            {
                MessageBox.Show("Please select a room.", "No Selection");
                return;
            }

            int roomId = _roomIds[lstRooms.SelectedIndex];
            try
            {
                _communicator.SendRequest(Serializer.SerializeJoinRoom(roomId));
                byte[] response = _communicator.ReceiveResponse();
                int status = Deserializer.DeserializeStatus(response);

                if (status == 1)
                {
                    _alreadyInRoom = true;
                    btnJoin.Enabled = false;
                    LoadPlayersInRoom();
                }
                else
                {
                    MessageBox.Show("Failed to join room.", "Error");
                }
            }
            catch (Exception ex)
            {
                MessageBox.Show("Error: " + ex.Message);
            }
        }

        private void LoadPlayersInRoom()
        {
            try
            {
                _communicator.SendRequest(Serializer.SerializeGetRoomState());
                byte[] response = _communicator.ReceiveResponse();
                var result = Deserializer.DeserializeGetRoomState(response);

                _totalQuestions = result.answerCount;
                _timePerQuestion = result.answerTimeout;

                lstPlayers.Items.Clear();
                lblPlayers.Visible = true;
                lstPlayers.Visible = true;

                if (result.players != null && result.players.Count > 0)
                {
                    lstPlayers.Items.Add("(Admin) " + result.players[0]);
                    for (int i = 1; i < result.players.Count; i++)
                        lstPlayers.Items.Add(result.players[i]);
                }
                else
                {
                    lstPlayers.Items.Add("No players yet.");
                }
            }
            catch (Exception ex)
            {
                MessageBox.Show("Error: " + ex.Message);
            }
        }

        private void btnRefresh_Click(object sender, EventArgs e)
        {
            if (!_alreadyInRoom) LoadRooms();
        }

        private void btnBack_Click(object sender, EventArgs e)
        {
            if (_alreadyInRoom)
            {
                try
                {
                    _communicator.SendRequest(Serializer.SerializeLeaveRoom());
                    _communicator.ReceiveResponse();
                }
                catch { }
            }
            _refreshTimer.Stop();
            this.Close();
        }

        private void btnCloseRoom_Click(object sender, EventArgs e)
        {
            try
            {
                _communicator.SendRequest(Serializer.SerializeCloseRoom());
                byte[] response = _communicator.ReceiveResponse();
                int status = Deserializer.DeserializeStatus(response);
                if (status == 1)
                {
                    _refreshTimer.Stop();
                    MessageBox.Show("Room closed!", "Closed");
                    this.Close();
                }
            }
            catch (Exception ex)
            {
                MessageBox.Show("Error: " + ex.Message);
            }
        }

        private void btnStartGame_Click(object sender, EventArgs e)
        {
            try
            {
                _communicator.SendRequest(Serializer.SerializeStartGame());
                byte[] response = _communicator.ReceiveResponse();
                int status = Deserializer.DeserializeStatus(response);
                if (status == 1)
                {
                    _refreshTimer.Stop();
                    OpenGameForm();
                }
            }
            catch (Exception ex)
            {
                MessageBox.Show("Error: " + ex.Message);
            }
        }

        private void lstHighScores_SelectedIndexChanged(object sender, EventArgs e) { }

    }
}
