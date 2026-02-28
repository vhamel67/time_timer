#define PIN_END_OF_COURSE 6
#define PIN_BEEP 17
#define PIN_MOTOR_1 18
#define PIN_MOTOR_2 19

#define DEBOUNCE_TIME 50

#define STEPS_PER_REVOLUTION (3600UL)
#define MS_PER_S (1000UL)
#define S_PER_MIN (60UL)
#define MIN_PER_HOUR (60UL)

#define STATE_STEP 0
#define STATE_WAIT 1

#define STEP_TIME 50
#define WAIT_TIME_10_MIN (10 * S_PER_MIN * MS_PER_S / STEPS_PER_REVOLUTION - STEP_TIME)
#define WAIT_TIME_15_MIN (15 * S_PER_MIN * MS_PER_S / STEPS_PER_REVOLUTION - STEP_TIME)
#define WAIT_TIME_30_MIN (30 * S_PER_MIN * MS_PER_S / STEPS_PER_REVOLUTION - STEP_TIME)
#define WAIT_TIME_1_H (MIN_PER_HOUR * S_PER_MIN * MS_PER_S / STEPS_PER_REVOLUTION - STEP_TIME)
#define WAIT_TIME_2_H (2 * MIN_PER_HOUR * S_PER_MIN * MS_PER_S / STEPS_PER_REVOLUTION - STEP_TIME)
#define WAIT_TIME_4_H (4 * MIN_PER_HOUR * S_PER_MIN * MS_PER_S / STEPS_PER_REVOLUTION - STEP_TIME)
#define WAIT_TIME_8_H (8 * MIN_PER_HOUR * S_PER_MIN * MS_PER_S / STEPS_PER_REVOLUTION - STEP_TIME)
#define WAIT_TIME_24_H (24 * MIN_PER_HOUR * S_PER_MIN * MS_PER_S / STEPS_PER_REVOLUTION - STEP_TIME)

#define BEEP_FREQUENCY 2000 // 2000
#define BEEP_TIME 200
#define BEEP_DELAY_SHORT 250
#define BEEP_DELAY_LONG 500

enum beepStateEnum {
  BEEP_1,
  BEEP_2,
  BEEP_3,
  BEEP_4,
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

int state = STATE_STEP;

int last_end_of_course = 1;
int end_of_course = 1;
int beep_state = BEEP_DONE;

int delay_chosen = 3;
int step_polarity = 0;

void setup()
{
  pinMode(PIN_END_OF_COURSE, INPUT);
  pinMode(PIN_MOTOR_1, OUTPUT);
  pinMode(PIN_MOTOR_2, OUTPUT);
  pinMode(PIN_BEEP, OUTPUT);

  // tone(PIN_BEEP, 1047, 500);
  // delay(600);
  // tone(PIN_BEEP, 1175, 500);
  // delay(600);
  // tone(PIN_BEEP, 1319, 500);
  // delay(600);
  // tone(PIN_BEEP, 1397, 500);
  // delay(600);
  // tone(PIN_BEEP, 1568, 500);
  // delay(600);
  // tone(PIN_BEEP, 1760, 500);
  // delay(600);
  // tone(PIN_BEEP, 1976, 500);
  // delay(600);
  // tone(PIN_BEEP, 2093, 500);
  // delay(1000);

  // tone(PIN_BEEP, 2093, 500);
  // delay(600);
  // tone(PIN_BEEP, 1976, 500);
  // delay(600);
  // tone(PIN_BEEP, 1760, 500);
  // delay(600);
  // tone(PIN_BEEP, 1568, 500);
  // delay(600);
  // tone(PIN_BEEP, 1397, 500);
  // delay(600);
  // tone(PIN_BEEP, 1319, 500);
  // delay(600);
  // tone(PIN_BEEP, 1175, 500);
  // delay(600);
  // tone(PIN_BEEP, 1047, 500);
  // delay(1000);

  state = STATE_STEP;
  step_polarity = 0;
  digitalWrite(PIN_MOTOR_1, LOW);
  digitalWrite(PIN_MOTOR_2, LOW);
}

void loop()
{
  unsigned long current_millis = millis();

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
      beep_state = BEEP_2;
      tone(PIN_BEEP, BEEP_FREQUENCY, BEEP_TIME);
      break;

    case BEEP_2:
      if (current_millis - last_beep_millis >= BEEP_DELAY_SHORT)
      {
        last_beep_millis = current_millis;
        beep_state = BEEP_3;
        tone(PIN_BEEP, BEEP_FREQUENCY, BEEP_TIME);
      }
      break;

    case BEEP_3:
      if (current_millis - last_beep_millis >= BEEP_DELAY_LONG)
      {
        last_beep_millis = current_millis;
        beep_state = BEEP_4;
        tone(PIN_BEEP, BEEP_FREQUENCY, BEEP_TIME);
      }
      break;

    case BEEP_4:
      if (current_millis - last_beep_millis >= BEEP_DELAY_SHORT)
      {
        last_beep_millis = current_millis;
        beep_state = BEEP_DONE;
        tone(PIN_BEEP, BEEP_FREQUENCY, BEEP_TIME);
      }
      break;

    case BEEP_DONE:
      // do nothing
      break;

    default:
      beep_state = BEEP_DONE;
      break;
  }

  if (end_of_course)
  {
    state = STATE_STEP;
    step_polarity = 0;
    digitalWrite(PIN_MOTOR_1, LOW);
    digitalWrite(PIN_MOTOR_2, LOW);
    if (!last_end_of_course)
    {
      beep_state = BEEP_1;
    }
  }
  else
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
