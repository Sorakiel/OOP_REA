class MonitoringServer:
    def receive_lcp(self, seconds):
        print("Received LCP:", seconds, "s")


class MetricsCollector:
    def forward_lcp(self, milliseconds):
        seconds = milliseconds / 1000
        self.server.receive_lcp(seconds)


class BrowserClient:
    def send_lcp(self, milliseconds):
        self.collector.forward_lcp(milliseconds)


server = MonitoringServer()
collector = MetricsCollector()
client = BrowserClient()

collector.server = server
client.collector = collector

client.send_lcp(1800)
