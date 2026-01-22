# Configuration Parameters Guide

**Complete explanation of all tunable parameters in `config.h` and how they affect robot movement**

---

## 🚗 MOTOR CONTROL PARAMETERS

### `MOTOR_SPEED` (Default: 100)
**What it does:** Base speed of motors during normal maze solving movement  
**Value range:** 0-255 (PWM duty cycle)  
**Effect on movement:**
- **Higher (120-150):** Robot moves faster through maze, completes runs quicker
- **Lower (60-90):** Robot moves slower, more time to react to walls
- **Too high (>180):** May overshoot turns, less stable wall following
- **Too low (<50):** Very slow, may stall on uneven surfaces

**When to adjust:** 
- Increase if robot is too cautious and slow
- Decrease if robot is crashing or losing wall tracking

---

### `TURN_SPEED` (Default: 80)
**What it does:** Motor speed during 90° and 180° turns  
**Value range:** 0-255 (PWM duty cycle)  
**Effect on movement:**
- **Higher (100-120):** Faster turns, quicker maze solving
- **Lower (60-80):** More precise turns, better encoder accuracy
- **Too high (>140):** Overshoots turns, wheel slippage, inaccurate angles
- **Too low (<50):** Very slow turns, may not complete rotation

**Relationship:** Should be **lower** than `MOTOR_SPEED` for precision  
**When to adjust:**
- Decrease if turns are overshooting (robot faces wrong direction)
- Increase if turns are too slow or wheels slip/stall

---

## 🔄 ENCODER PARAMETERS

### `TICKS_PER_REVOLUTION` (Default: 356)
**What it does:** Number of encoder pulses per complete wheel rotation  
**Value range:** Depends on your encoder hardware (typically 200-500)  
**Effect on movement:**
- **Incorrect value:** Turns will be inaccurate (under-rotate or over-rotate)
- **Too high:** Robot turns less than 90°
- **Too low:** Robot turns more than 90°

**Critical:** MUST be calibrated for your specific encoders!  
**How to calibrate:** Run `make calibrate`, count ticks per full rotation

---

### `WHEEL_DIAMETER_CM` (Default: 4.2)
**What it does:** Diameter of your robot's wheels in centimeters  
**Value range:** Measure with ruler (typically 3.0-6.0 cm)  
**Effect on movement:**
- Affects distance calculations for turns
- **Incorrect value:** Turns will be wrong angle
- Used in formula: `circumference = π × diameter`

**How to measure:** Use calipers or ruler across wheel center

---

### `WHEELBASE_CM` (Default: 10.0)
**What it does:** Distance between center of left and right wheels  
**Value range:** Measure with ruler (typically 8-15 cm)  
**Effect on movement:**
- Critical for turn angle calculation
- **Too large:** Robot turns less than intended angle
- **Too small:** Robot turns more than intended angle

**How to measure:** Distance from center of left wheel to center of right wheel

---

### `TURN_TOLERANCE` (Default: 5)
**What it does:** Acceptable encoder error when completing turns (in ticks)  
**Value range:** 3-10 ticks typical  
**Effect on movement:**
- **Higher (8-10):** Turns complete faster but less precise
- **Lower (2-4):** More precise turns but may oscillate trying to hit exact count
- **Too low (<2):** Robot may get stuck trying to hit exact encoder count

**When to adjust:**
- Increase if robot oscillates at end of turns
- Decrease if turns are consistently off by small amounts

---

## 📏 ENCODER CORRECTION PARAMETERS

### `ENCODER_CORRECTION_GAIN` (Default: 0.10)
**What it does:** Strength of encoder-based straight-line correction  
**Value range:** 0.0-1.0 (percentage)  
**Effect on movement:**
- **Higher (0.15-0.20):** Stronger correction for straight lines, less drift
- **Lower (0.05-0.08):** Gentler correction, smoother movement
- **Too high (>0.30):** Robot oscillates/zigzags trying to go straight
- **Too low (<0.03):** Robot drifts, doesn't maintain straight path

**When to adjust:**
- Increase if robot drifts while moving straight
- Decrease if robot wobbles/zigzags on straight paths

---

### `ENCODER_MAX_CORRECTION` (Default: 15)
**What it does:** Maximum speed difference encoders can create between motors  
**Value range:** 10-30 typical  
**Effect on movement:**
- **Higher (20-30):** Stronger corrections, faster drift recovery
- **Lower (5-15):** Gentler corrections, smoother movement
- **Too high (>40):** Jerky movements, robot fights itself
- **Too low (<5):** Can't correct drift effectively

**When to adjust:**
- Increase if robot can't correct drift fast enough
- Decrease if movements are too jerky

---

### `ENCODER_DEADBAND` (Default: 5)
**What it does:** Ignores encoder differences below this value (in ticks)  
**Value range:** 3-10 ticks  
**Effect on movement:**
- **Higher (8-10):** Smoother motion, ignores small differences
- **Lower (2-4):** More responsive, corrects tiny errors
- **Too high (>15):** Noticeable drift before correction starts
- **Too low (<2):** Constant tiny corrections, jittery movement

**When to adjust:**
- Increase if robot is jittery on straight paths
- Decrease if robot drifts before correcting

---

## 🧱 WALL FOLLOWING PARAMETERS

### `TARGET_WALL_DISTANCE` (Default: 8)
**What it does:** Desired distance from side walls in centimeters  
**Value range:** 5-15 cm typical  
**Effect on movement:**
- **Higher (10-15):** Robot stays further from walls, safer but less stable
- **Lower (5-8):** Robot hugs walls closely, more stable tracking
- **Too high (>20):** May lose wall tracking, treated as "no wall"
- **Too low (<4):** Risk of collision, sensors too close

**When to adjust:**
- Increase if robot is scraping walls
- Decrease if robot is unstable following walls

---

### `MIN_WALL_DISTANCE` (Default: 2)
**What it does:** Minimum sensor reading to consider as valid wall detection  
**Value range:** 1-5 cm  
**Effect on movement:**
- Filters out sensor noise and false readings
- **Too high:** May ignore actual walls
- **Too low:** Noise may trigger false wall detection

**When to adjust:** Rarely needs changing, only if sensors give false readings

---

### `MAX_WALL_DISTANCE` (Default: 20)
**What it does:** Maximum distance to still consider wall present  
**Value range:** 15-30 cm  
**Effect on movement:**
- Readings above this = "no wall, open space"
- **Higher (25-30):** Robot tracks walls from further away
- **Lower (10-15):** Robot only follows close walls
- Affects when robot switches between wall-following modes

**When to adjust:**
- Increase if robot loses wall tracking in wide corridors
- Decrease if robot tries to follow distant objects

---

### `FRONT_STOP_DISTANCE` (Default: 15)
**What it does:** Distance from front wall that triggers stop/turn decision  
**Value range:** 10-20 cm  
**Effect on movement:**
- **Higher (18-25):** Robot stops/turns earlier, very safe
- **Lower (8-12):** Robot gets closer to walls before turning
- **Too high:** Wastes maze space, inefficient paths
- **Too low (<8):** Risk of collision before stopping

**When to adjust:**
- Increase if robot is hitting front walls
- Decrease if robot stops too far from front walls

---

## 🎛️ PID TUNING PARAMETERS

### `PID_KP` (Proportional Gain, Default: 1.2)
**What it does:** Immediate response to current error  
**Effect on movement:**
- **Higher (1.5-2.0):** Fast reaction to walls, aggressive correction
- **Lower (0.5-1.0):** Gentle reaction, smooth movement
- **Too high (>3.0):** Oscillation, robot wobbles side-to-side
- **Too low (<0.3):** Sluggish response, slow corrections

**Symptoms of wrong value:**
- Too high: Robot zigzags along corridor
- Too low: Robot drifts slowly, doesn't correct quickly

---

### `PID_KI` (Integral Gain, Default: 0.03)
**What it does:** Eliminates steady-state drift over time  
**Effect on movement:**
- **Higher (0.05-0.08):** Stronger elimination of persistent drift
- **Lower (0.01-0.02):** Gentler, less risk of overshoot
- **Too high (>0.15):** Overshoot, robot swings past target
- **Too low (<0.01):** Never eliminates steady drift

**Symptoms of wrong value:**
- Too high: Robot overshoots wall position, swings back and forth
- Too low: Robot gradually drifts even with walls present

---

### `PID_KD` (Derivative Gain, Default: 0.6)
**What it does:** Dampens oscillations, smooths response  
**Effect on movement:**
- **Higher (0.8-1.2):** More damping, very smooth, no overshoot
- **Lower (0.2-0.4):** Less damping, faster response, may oscillate
- **Too high (>2.0):** Sluggish, slow to react to changes
- **Too low (<0.1):** Oscillates, overshoots corrections

**Symptoms of wrong value:**
- Too high: Robot reacts very slowly to walls
- Too low: Robot bounces/oscillates approaching target distance

---

### `WALL_MAX_CORRECTION` (Default: 25)
**What it does:** Maximum speed adjustment from wall PID controller  
**Value range:** 15-40 typical  
**Effect on movement:**
- **Higher (30-40):** Aggressive wall corrections, fast centering
- **Lower (15-25):** Gentle corrections, smooth movement
- **Too high (>50):** Jerky movements, robot fights walls
- **Too low (<10):** Can't correct wall position effectively

**When to adjust:**
- Increase if robot can't center between walls fast enough
- Decrease if wall corrections are too aggressive/jerky

---

### `INTEGRAL_LIMIT` (Default: 60.0)
**What it does:** Anti-windup limit prevents integral term from accumulating too much  
**Effect on movement:**
- Prevents massive overshoot after long periods of error
- **Too high:** Integral windup, huge overshoot
- **Too low:** Integral never helps eliminate drift

**When to adjust:** Rarely needs changing, only if severe overshoot occurs

---

### `DERIVATIVE_FILTER` (Default: 0.7)
**What it does:** Smoothing factor for derivative calculation (0.0-1.0)  
**Effect on movement:**
- **Higher (0.8-0.9):** Very smooth D term, ignores noise
- **Lower (0.4-0.6):** More responsive D term, may be noisy
- **Too high (>0.95):** D term too sluggish
- **Too low (<0.3):** D term reacts to sensor noise

**When to adjust:**
- Increase if robot is jittery from sensor noise
- Decrease if robot doesn't respond to rapid changes

---

## ⚖️ CONTROL FUSION PARAMETERS

### `ENCODER_WEIGHT` (Default: 0.4)
**What it does:** Portion of correction from encoder feedback (0.0-1.0)  
**Effect on movement:**
- **Higher (0.5-0.7):** More reliance on encoders for straight lines
- **Lower (0.2-0.3):** More reliance on wall sensors
- **Must sum with `WALL_WEIGHT` to 1.0**

**When to adjust:**
- Increase if wall following is too aggressive
- Decrease if robot drifts on straight paths

---

### `WALL_WEIGHT` (Default: 0.6)
**What it does:** Portion of correction from wall sensors (0.0-1.0)  
**Effect on movement:**
- **Higher (0.7-0.8):** Robot follows walls very closely
- **Lower (0.2-0.4):** Robot relies more on going straight
- **Must sum with `ENCODER_WEIGHT` to 1.0**

**When to adjust:**
- Increase if robot doesn't track walls well
- Decrease if robot is too sensitive to wall positions

---

## ⏱️ TIMING PARAMETERS

### `CONTROL_PERIOD_MS` (Default: 50)
**What it does:** How often control loop updates motor speeds (milliseconds)  
**Effect on movement:**
- **Lower (30-40ms):** More responsive, frequent updates
- **Higher (60-80ms):** Less CPU load, slower response
- **Too low (<20ms):** CPU overload, unstable
- **Too high (>100ms):** Sluggish, jerky movements

**When to adjust:**
- Decrease if robot response is too slow
- Increase if system is unstable or CPU overloaded

---

### `SENSOR_UPDATE_MS` (Default: 100)
**What it does:** How often ultrasonic sensors are read (milliseconds)  
**Effect on movement:**
- **Lower (50-80ms):** More frequent wall readings
- **Higher (120-150ms):** Less CPU load, slower reaction
- **Too low (<40ms):** Sensors interfere with each other
- **Too high (>200ms):** Misses walls, delayed detection

**When to adjust:**
- Decrease if robot misses walls at high speed
- Increase if sensors give erratic readings

---

## 🧩 MAZE SOLVING PARAMETERS

### `MAZE_LEFT_THRESHOLD` (Default: 20)
**What it does:** Sensor distance indicating "no left wall" for left turn  
**Value range:** 15-30 cm  
**Effect on movement:**
- **Higher (25-30):** Detects left openings from further away
- **Lower (12-18):** Only detects clear left openings
- **Too high:** May turn at narrow gaps
- **Too low:** Misses left turn opportunities

**When to adjust:**
- Increase if robot misses left turns
- Decrease if robot tries to turn at small gaps

---

### `MAZE_FRONT_THRESHOLD` (Default: 20)
**What it does:** Sensor distance indicating "clear path ahead"  
**Value range:** 15-30 cm  
**Effect on movement:**
- Same logic as other thresholds
- Determines when robot thinks front is clear

---

### `MAZE_RIGHT_THRESHOLD` (Default: 20)
**What it does:** Sensor distance indicating "no right wall" for right turn  
**Value range:** 15-30 cm  
**Effect on movement:**
- Same as left threshold
- Right turn is lower priority in left-hand rule

---

### `MAZE_DECISION_DELAY` (Default: 200)
**What it does:** Pause before making turn decision (milliseconds)  
**Effect on movement:**
- **Higher (300-400ms):** More time for sensors to stabilize
- **Lower (100-150ms):** Faster decisions, quicker maze solving
- **Too low:** False readings, wrong decisions
- **Too high:** Slow maze solving

**When to adjust:**
- Increase if robot makes wrong turn decisions
- Decrease if robot is too slow deciding

---

### `MAZE_FORWARD_TIME` (Default: 800)
**What it does:** Time to move forward after completing a turn (milliseconds)  
**Effect on movement:**
- **Higher (1000-1200ms):** Clears intersection fully
- **Lower (500-700ms):** Faster but may turn in wrong spot
- **Too low:** Turns before clearing intersection
- **Too high:** Wastes time moving too far forward

**When to adjust:**
- Increase if robot turns in middle of intersections
- Decrease if robot moves too far past intersections

---

### `MAZE_OPENING_DELAY` (Default: 400)
**What it does:** Wait time after detecting opening before turning (milliseconds)  
**Effect on movement:**
- **Higher (500-700ms):** Robot travels further before turning
- **Lower (200-300ms):** Robot turns sooner at openings
- **Too low:** Turns at transient gaps/noise
- **Too high:** Travels too far past intersection

**Critical for:** Preventing premature turns at small gaps  
**When to adjust:**
- Increase if robot turns too early at intersections
- Decrease if robot misses turn opportunities

---

## 🔧 Quick Tuning Guide

### Robot wobbles/oscillates:
- Decrease `PID_KP`
- Increase `PID_KD`
- Increase `ENCODER_DEADBAND`

### Robot drifts on straight paths:
- Increase `ENCODER_CORRECTION_GAIN`
- Increase `ENCODER_WEIGHT`
- Decrease `ENCODER_DEADBAND`

### Robot doesn't follow walls:
- Increase `WALL_WEIGHT`
- Increase `PID_KP`
- Check `TARGET_WALL_DISTANCE`

### Turns are inaccurate:
- Recalibrate `TICKS_PER_REVOLUTION`
- Check `WHEEL_DIAMETER_CM` and `WHEELBASE_CM`
- Adjust `TURN_TOLERANCE`

### Robot is too aggressive:
- Decrease `MOTOR_SPEED`
- Decrease `TURN_SPEED`
- Decrease `WALL_MAX_CORRECTION`

### Robot is too slow:
- Increase `MOTOR_SPEED`
- Increase `TURN_SPEED`
- Decrease `MAZE_DECISION_DELAY`

---

**Remember:** Change ONE parameter at a time and test!
