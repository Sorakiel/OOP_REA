class Measurement:
    def set_milliseconds(self, value):
        self.milliseconds = value


class LcpMeasurement(Measurement):
    def printInfo(self):
        print("LCP:", self.milliseconds, "ms")


measurement = LcpMeasurement()
measurement.set_milliseconds(1800)
measurement.printInfo()
