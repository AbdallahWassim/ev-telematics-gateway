using System;
using System.Net.Sockets;
using System.Text;
using System.Text.Json;
using System.Threading.Tasks;

namespace AgriMonitor
{
    // C# TCP Client for Desktop Monitoring Tool
    public class TelemetryClient : IDisposable
    {
        private TcpClient _client;
        private NetworkStream _stream;
        public event EventHandler<TelemetryData> OnDataReceived;

        public async Task ConnectAsync(string ipAddress, int port)
        {
            _client = new TcpClient();
            await _client.ConnectAsync(ipAddress, port);
            _stream = _client.GetStream();
            
            _ = StartListeningAsync();
        }

        private async Task StartListeningAsync()
        {
            byte[] buffer = new byte[1024];
            try
            {
                while (true)
                {
                    int bytesRead = await _stream.ReadAsync(buffer, 0, buffer.Length);
                    if (bytesRead == 0) break;

                    string json = Encoding.UTF8.GetString(buffer, 0, bytesRead);
                    var data = JsonSerializer.Deserialize<TelemetryData>(json);
                    
                    OnDataReceived?.Invoke(this, data);
                }
            }
            catch (Exception ex)
            {
                Console.WriteLine($"Connection lost: {ex.Message}");
            }
        }

        public void Dispose()
        {
            _stream?.Dispose();
            _client?.Dispose();
        }
    }

    public class TelemetryData
    {
        public float PhLevel { get; set; }
        public float EcLevel { get; set; }
        public string CurrentState { get; set; }
    }
}
