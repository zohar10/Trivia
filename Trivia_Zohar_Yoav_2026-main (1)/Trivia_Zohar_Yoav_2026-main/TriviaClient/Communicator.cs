using System;
using System.Net.Sockets;
using System.Text;

namespace TriviaClient
{
    public class Communicator
    {
        private TcpClient _client;
        private NetworkStream _stream;
        private const string ServerIp = "127.0.0.1";
        private const int ServerPort = 8200;

        public Communicator()
        {
            _client = new TcpClient();
        }

        /// Connects the client to the C++ server using TCP.
        /// Input: None.
        /// Output: None. Throws an exception if connection fails.
        public void Connect()
        {
            try
            {
                if (!_client.Connected)
                {
                    _client.Connect(ServerIp, ServerPort);
                    _stream = _client.GetStream();
                    Console.WriteLine("Connected to server successfully!");
                }
            }
            catch (Exception ex)
            {
                throw new Exception("Could not connect to server: " + ex.Message);
            }
        }

        /// Sends a raw byte array request to the connected server.
        /// Input: byte[] data - The binary data representing the request packet.
        /// Output: None.
        public void SendRequest(byte[] data)
        {
            if (_stream != null && _client.Connected)
            {
                _stream.Write(data, 0, data.Length);
            }
        }

        /// Receives a response from the connected server.
        /// Input: int bufferSize - The size of the buffer to read the response into.
        /// Output: byte[] - The response data from the server.
        public byte[] ReceiveResponse()
        {
            // אין כאן שום בלוק "trash" - הוא הסיבה לבעיה!
            byte[] header = ReadExactly(5);
            byte[] lengthBytes = new byte[4];
            Array.Copy(header, 1, lengthBytes, 0, 4);
            if (BitConverter.IsLittleEndian) Array.Reverse(lengthBytes);
            int jsonLength = BitConverter.ToInt32(lengthBytes, 0);
            byte[] jsonBytes = ReadExactly(jsonLength);
            byte[] fullPacket = new byte[5 + jsonLength];
            Array.Copy(header, 0, fullPacket, 0, 5);
            Array.Copy(jsonBytes, 0, fullPacket, 5, jsonLength);
            return fullPacket;
        }
        private byte[] ReadExactly(int length)
        {
            byte[] buffer = new byte[length];
            int totalRead = 0;

            while (totalRead < length)
            {
                int read = _stream.Read(buffer, totalRead, length - totalRead);
                if (read == 0) 
                    throw new Exception("Server disconnected unexpectedly.");

                totalRead += read;
            }
            return buffer;
        }
        public void ClearStream()
        {
            if (_stream != null && _stream.DataAvailable)
            {
                byte[] buffer = new byte[1024];
                _stream.Read(buffer, 0, buffer.Length);
            }
        }
    }
}