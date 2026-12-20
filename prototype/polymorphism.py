class LcpMetric:
    def is_good(self, milliseconds):
        return milliseconds <= 2500


class InpMetric:
    def is_good(self, milliseconds):
        return milliseconds <= 200


def print_status(metric, milliseconds):
    if metric.is_good(milliseconds) == True:
        print("Good")
    else:
        print("Needs improvement")


lcp = LcpMetric()
inp = InpMetric()

print("LCP: ", end="")
print_status(lcp, 300)

print("INP: ", end="")
print_status(inp, 300)
