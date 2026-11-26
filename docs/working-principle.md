# Working principle — tri-lobe wheel stair climbing

1. **Roll** – on flat ground the three-lobed wheel rolls from lobe to lobe.
2. **Contact** – when the robot reaches a step, one lobe touches the riser. The curved,
   concave edge between lobes stops it slipping off the step nose.
3. **Pivot** – the motor keeps turning, so the wheel pivots about the step edge and lifts
   the axle (and the front of the robot) upward.
4. **Land** – the next lobe lands on the tread. The rear wheels are dragged up by the
   spine and the cycle repeats on the next step.

**Steering:** each wheel has its own motor on one L298N channel. Both forward = straight /
climb; opposite directions = turn on the spot (differential steering).

**Stability:** the long spine and rear wheels keep the centre of gravity forward of the
rear contact point so the robot does not flip backwards while a wheel pivots.
