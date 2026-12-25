#include <Arduino.h>

#include "MIDI.cpp"
#include "LED.cpp"
#include "OUT.cpp"
#include "Sequence.cpp"


MIDI midi;
LED led;
OUT output;
Sequence seq;

bool led_on = false;

int tempo = 10;
float on_off_ratio = 0.8;

bool is_on_phase;
unsigned long loop_start;
int loop_time;
unsigned long last_step;

 
void setup()
{
  Serial.begin(9600);
  pinMode(5, OUTPUT);
  midi.begin();
  led.begin();
  output.begin();

  Serial.println("Start");

  delay( 200 );
  digitalWrite(5, HIGH);
  delay(1000);
  digitalWrite(5, LOW);
  //midi.notes.add(65);
  //midi.notes.add(66);
 // midi.notes.add(60);
}

void loop()
{
  loop_time = millis()-loop_start;
  loop_start = millis();
  
  midi.read();

  led.set_seq(&seq);
  led.set_playing(&midi.notes);
  // led.set_pedal(midi.pedal);
  led.show();

  if(midi.notes.len>0)
  {
    output.play_note(midi.notes.data[midi.notes.len-1]);
  }else
  {
    output.clear_note();
  }
  // if(midi.notes.len>0)
  // {
  //   seq.buffer(midi.notes.data[midi.notes.len-1]);
  // }

  delay(2);

  // if(is_on_phase)
  // {
  //   if(last_step-loop_start+(1000.0/tempo*on_off_ratio) < loop_time)
  //   {
  //     if (midi.pedal)
  //     {
  //       seq.step();
  //     }

  //     if(seq.buffered_note != 0)
  //     {
  //       output.play_note(seq.buffered_note);
  //     }else
  //     {
  //       output.play_note(seq.play());
  //     }

  //     seq.buffered_note = 0;
  //     is_on_phase = false;
  //     last_step = millis();
  //   }
  // }else
  // {
  //   if(last_step-loop_start+(1000.0/tempo*(1-on_off_ratio)) < loop_time)
  //   {
  //     output.clear_note();

  //     is_on_phase = true;
  //     last_step = millis();
  //   }
  // }

}


