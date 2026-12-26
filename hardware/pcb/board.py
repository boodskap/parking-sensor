"""Parking sensor board. x and y are the case's own (its middle = 0, 0)."""
from boardkit import Board, run
b = Board("parking_sensor", "Parking sensor board", date="2026-12-26",
          outline=[(-39.6, -35.2), (-8.6, -35.2, 2.4), (-8.6, 1.6, 2.4), (-39.6, 1.6)],
          texts=[("+", -15.4, -30.1, {"size": 0.9}), ("-", -15.4, -32.1, {"size": 0.9}), ("3V", -16.1, -9.75, {"size": 0.8}),
                 ("G", -16.1, -12.25, {"size": 0.8}), ("CL", -16.1, -14.75, {"size": 0.8}), ("DA", -16.1, -17.25, {"size": 0.8})],
          notes=["Pins as in parking_sensor.ino: D6 SCL, D7 SDA of the magnetic sensor. D0 is free.",
                 "The magnetic sensor board lies beside this one and joins J2 by four short wires."])
b.core(xiao=(-28.1, -26.1), wio=(-28.1, -7.5), rot=90, d0=None, d6="SCL", d7="SDA")
b.battery(plug=(-11.7, -30.1), fet=(-25.4, -3.9), res=(-29.6, -3.9), plug_rot=-90, fet_rot=180, res_rot=180)
b.radio_caps(c10u=(-34.0, -10.9), c100n=(-34.0, -8.3))
B = "Magnetic sensor"
b.jst("J2", "XH", 4, "SENSOR", {1: "OUT_3V3", 2: "GND", 3: "SCL", 4: "SDA"}, (-11.5, -13.5), -90, None, B)
# In case the bought sensor board has no pull-up resistors, or weak ones. They take no current while the sensor sleeps.
b.res("R2", "10k", {1: "+3V3", 2: "SCL"}, (-25.4, -11.1), 0, block=B)
b.res("R3", "10k", {1: "+3V3", 2: "SDA"}, (-25.4, -8.5), 0, block=B)
b.res("R4", "47", {1: "+3V3", 2: "OUT_3V3"}, (-21.6, -5.9), 90, block=B)
b.cap("C3", "10uF", {1: "OUT_3V3", 2: "GND"}, (-29.8, -10.9), 0, "0805", "X5R 10 V", B)
run(b)
