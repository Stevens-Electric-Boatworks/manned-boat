"""
we really only have one thing we need to do here,

track state of errors add and delatching when necessary and sending errors to fault man
"""

from boat_data_interfaces.srv import AlarmRaise

class LocalAlarms:


    def __init__(self, node):
        self.node = node
        self.alarms = set()
        self.client = node.create_client(AlarmRaise, "/fault_man/raise")

    def delatch_alarm(self, code):
        self.alarms.discard(code)

    def add_error(self, code):
        if code in self.alarms:
            return
        if not self.client.service_is_ready():
            # maybe we add a loop delay here for a check? because rn this just loses the fucking error anyways
            return

        self.alarms.add(code)

        req = AlarmRaise.Request()
        req.alarm.error_code = code
        req.alarm.timestamp = self.node.get_clock().now().to_msg()

        self.client.call_async(req)