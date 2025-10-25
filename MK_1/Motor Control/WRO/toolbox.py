class ToolBox:
    def __init__(self, ik_solver, wrist_angle=0):
        self.ik = ik_solver
        self.wrist = wrist_angle

    def _to_angles(self, coords):
        x, y, z = coords
        return self.ik.compute(x, y, z, self.wrist)

    def home(self):
        return self._to_angles([100, 0, 100])

    def grabPense(self):
        return self._to_angles([120, 0, 30])

    def grabKargaBurnu(self):
        return self._to_angles([120, 0, 80])

    def grabTornavida(self):
        return self._to_angles([180, 0, 50])

    def grabLokma(self):
        return self._to_angles([100, 0, 150])

    def grabYanKeski(self):
        return self._to_angles([100, 0, 10])

    def grabAllen(self):
        return self._to_angles([200, 50, 40])
