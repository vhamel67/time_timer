#define PIN_END_OF_COURSE 6
#define PIN_BEEP 17
#define PIN_MOTOR_1 18
#define PIN_MOTOR_2 19
#define PIN_TIME_15MIN 12
#define PIN_TIME_1HOUR 11
// comnnected but not working
// #define PIN_TIME_2HOUR 10
// #define PIN_TIME_4HOUR 9
// #define PIN_TIME_8HOUR 8

#define PIN_VOLUME_HALF 14
#define PIN_VOLUME_FULL 15

#define DEBOUNCE_TIME 100
#define NUM_TICKS_AFTER_END_OF_COURSE 4

#define STEPS_PER_REVOLUTION (3600UL)
#define MS_PER_S (1000UL)
#define S_PER_MIN (60UL)
#define MIN_PER_HOUR (60UL)

#define STATE_STEP 0
#define STATE_WAIT 1

#define STEP_TIME 20
#define WAIT_TIME_10_MIN (10 * S_PER_MIN * MS_PER_S / STEPS_PER_REVOLUTION - STEP_TIME)
#define WAIT_TIME_15_MIN (15 * S_PER_MIN * MS_PER_S / STEPS_PER_REVOLUTION - STEP_TIME)
#define WAIT_TIME_30_MIN (30 * S_PER_MIN * MS_PER_S / STEPS_PER_REVOLUTION - STEP_TIME)
#define WAIT_TIME_1_H (MIN_PER_HOUR * S_PER_MIN * MS_PER_S / STEPS_PER_REVOLUTION - STEP_TIME)
#define WAIT_TIME_2_H (2 * MIN_PER_HOUR * S_PER_MIN * MS_PER_S / STEPS_PER_REVOLUTION - STEP_TIME)
#define WAIT_TIME_4_H (4 * MIN_PER_HOUR * S_PER_MIN * MS_PER_S / STEPS_PER_REVOLUTION - STEP_TIME)
#define WAIT_TIME_8_H (8 * MIN_PER_HOUR * S_PER_MIN * MS_PER_S / STEPS_PER_REVOLUTION - STEP_TIME)
#define WAIT_TIME_24_H (24 * MIN_PER_HOUR * S_PER_MIN * MS_PER_S / STEPS_PER_REVOLUTION - STEP_TIME)

#define BEEP_FREQUENCY_FULL 1500
#define BEEP_FREQUENCY_HALF 500
#define BEEP_TIME 250
#define BEEP_DELAY_SHORT 300
#define BEEP_DELAY_LONG 500

enum beepStateEnum {
  BEEP_1,
  BEEP_2,
  BEEP_3,
  BEEP_4,
  BEEP_5,
  BEEP_6,
  BEEP_7,
  BEEP_8,
  BEEP_DONE
};

const unsigned int delay_table[] = {WAIT_TIME_10_MIN,
                                    WAIT_TIME_15_MIN,
                                    WAIT_TIME_30_MIN,
                                    WAIT_TIME_1_H,
                                    WAIT_TIME_2_H,
                                    WAIT_TIME_4_H,
                                    WAIT_TIME_8_H,
                                    WAIT_TIME_24_H};

unsigned long last_millis = 0;
unsigned long last_beep_millis = 0;
unsigned long last_debounce_millis = 0;
unsigned int end_of_course_ticks = 0;

int state = STATE_STEP;

int last_end_of_course = 1;
int end_of_course = 1;
int beep_state = BEEP_DONE;

int delay_chosen = 1;
int step_polarity = 0;
int beep_frequency = 0;

int motor_run_allowed = 0;
int beep_over = 0;

void setup()
{
  pinMode(PIN_END_OF_COURSE, INPUT);
  pinMode(PIN_MOTOR_1, OUTPUT);
  pinMode(PIN_MOTOR_2, OUTPUT);
  pinMode(PIN_BEEP, OUTPUT);

  pinMode(PIN_TIME_15MIN, INPUT_PULLUP);
  pinMode(PIN_TIME_1HOUR, INPUT_PULLUP);
  // pinMode(PIN_TIME_2HOUR, INPUT_PULLUP);
  // pinMode(PIN_TIME_4HOUR, INPUT_PULLUP);
  // pinMode(PIN_TIME_8HOUR, INPUT_PULLUP);

  pinMode(PIN_VOLUME_HALF, INPUT_PULLUP);
  pinMode(PIN_VOLUME_FULL, INPUT_PULLUP);

  state = STATE_STEP;
  step_polarity = 0;
  digitalWrite(PIN_MOTOR_1, LOW);
  digitalWrite(PIN_MOTOR_2, LOW);

  if (!digitalRead(PIN_END_OF_COURSE))
  {
    end_of_course = 1;
    last_end_of_course = 1;
    end_of_course_ticks = NUM_TICKS_AFTER_END_OF_COURSE;
    beep_over = 1;
  }
}

void loop()
{
  unsigned long current_millis = millis();

  if (!digitalRead(PIN_TIME_15MIN))
  {
    delay_chosen = 1;
  }
  else if (!digitalRead(PIN_TIME_1HOUR))
  {
    delay_chosen = 3;
  }
  else
  {
    delay_chosen = 2;
  }

  if (!digitalRead(PIN_VOLUME_FULL))
  {
    beep_frequency = BEEP_FREQUENCY_FULL;
  }
  else if (!digitalRead(PIN_VOLUME_HALF))
  {
    beep_frequency = BEEP_FREQUENCY_HALF;
  }
  else
  {
    beep_frequency = 0;
  }

  if (current_millis - last_debounce_millis >= DEBOUNCE_TIME)
  {
    last_end_of_course = end_of_course;
    end_of_course = !digitalRead(PIN_END_OF_COURSE);
    last_debounce_millis = current_millis;
  }

  switch(beep_state)
  {
    case BEEP_1:
      last_beep_millis = current_millis;
      beep_state++;
      tone(PIN_BEEP, beep_frequency, BEEP_TIME);
      break;

    case BEEP_2:
    case BEEP_4:
    case BEEP_6:
    case BEEP_8:
      if (current_millis - last_beep_millis >= BEEP_DELAY_SHORT)
      {
        last_beep_millis = current_millis;
        beep_state++;
        tone(PIN_BEEP, beep_frequency, BEEP_TIME);
      }
      break;

    case BEEP_3:
    case BEEP_5:
    case BEEP_7:
      if (current_millis - last_beep_millis >= BEEP_DELAY_LONG)
      {
        last_beep_millis = current_millis;
        beep_state++;
        tone(PIN_BEEP, beep_frequency, BEEP_TIME);
      }
      break;

    case BEEP_DONE:
      // do nothing
      break;

    default:
      beep_state = BEEP_DONE;
      break;
  }

  motor_run_allowed = 1;

  if (end_of_course)
  {
    if (!last_end_of_course)
    {
      end_of_course_ticks = 0;
    }

    if (end_of_course_ticks >= NUM_TICKS_AFTER_END_OF_COURSE)
    {
      motor_run_allowed = 0;

      state = STATE_STEP;
      step_polarity = 0;
      digitalWrite(PIN_MOTOR_1, LOW);
      digitalWrite(PIN_MOTOR_2, LOW);

      if (!beep_over)
      {
        if (beep_frequency)
        {
          beep_state = BEEP_1;
        }
        beep_over = 1;
      }
    }
  }
  else
  {
    beep_over = 0;
  }
  
  if (motor_run_allowed)
  {
    switch (state)
    {
      case STATE_STEP:
        if (current_millis - last_millis >= delay_table[delay_chosen])
        {
          if (step_polarity)
          {
            digitalWrite(PIN_MOTOR_1, HIGH);
          }
          else
          {
            digitalWrite(PIN_MOTOR_2, HIGH);
          }

          if (end_of_course)
          {
            end_of_course_ticks++;
          }

          step_polarity = !step_polarity;

          last_millis = current_millis;
          state = STATE_WAIT;
        }
        break;

      case STATE_WAIT:
        if (current_millis - last_millis >= STEP_TIME)
        {
          digitalWrite(PIN_MOTOR_1, LOW);
          digitalWrite(PIN_MOTOR_2, LOW);
          last_millis = current_millis;
          state = STATE_STEP;
        }
        break;

      default:
        state = STATE_STEP;
        step_polarity = 0;
        last_millis = current_millis;
        digitalWrite(PIN_MOTOR_1, LOW);
        digitalWrite(PIN_MOTOR_2, LOW);
        break;
    }
  }
}
