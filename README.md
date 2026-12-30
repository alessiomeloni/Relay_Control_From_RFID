# Relay_Control_From_RFID

> Open the door with a card, like in the movies.

An Arduino, an RFID reader and a relay. A known tag gives a happy beep and opens the lock. An unknown tag gets "ACCESSO NEGATO" and five angry beeps.

## Two versions

- `Relay_Control_From_RFID.ino`: RC522 reader, display, relay on pin 2.
- `Relay_Control_From_RFIDV.2`: 125 kHz Wiegand reader, no display, relay on pin 7.

## Try it

Put the IDs of your tags in `adminID`. The IDs here are examples, so they do not open my door.

Libraries: `LiquidCrystal_I2C` and `RFID` (RC522) for the first version, `Wiegand` for the second one.

## What changed since then

- The loop now stops at the end of the list of tags. Before, it continued into the memory of the Arduino to look for more friends.

I tested the logic with simulated libraries, not on a real board.

The first commit is the code as I wrote it, without keys and personal data. The second commit is the small push that it needed to start again.

## Vintage code, handle with care

I wrote this in 2019 and 2020, when I was a kid with a lot of enthusiasm and very little experience.
No AI, no autocomplete that thinks for you: only me, a search engine and too many `print()`.

It is not perfect. There are strange names, brave decisions and comments that I would not write today.
But every line was typed by hand, and today almost nobody does that anymore.
So I keep it like an old vinyl record: it crackles a bit, and that is why it is beautiful.
