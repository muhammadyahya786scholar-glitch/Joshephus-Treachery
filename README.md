# The Josephus Circle

A cinematic 3D browser game built on the classic **Josephus problem**. People stand in a circle, every K-th person is executed, and the last one standing must face the Arbitrator in a duel.

**Play it here:** https://muhammadyahya786scholar-glitch.github.io/Joshephus-Treachery/

> Contains stylised violence (sword fights and blood).

## How to play

1. Click the screen to enter. This also starts the music.
2. Choose the number of **People (N)**, from 2 to 60, and the **Skip (K)**, from 1 to 99.
3. Press **BEGIN THE COUNT** and watch the circle shrink.

Press **M** to mute or unmute the music.

## How it works

The circle is a queue:

1. Everyone joins the queue in order, from a random starting person.
2. Each round, the first K-1 people move to the back of the queue.
3. The K-th person is removed.
4. This repeats until one person is left.

Because the starting person is random, the same N and K can give a different survivor each time.

```js
execute(K) {
  const s = (K - 1) % this.size;
  for (let i = 0; i < s; i++) this.enqueue(this.dequeue());
  return this.dequeue();
}
```

The `% this.size` skips full laps of the circle, which don't change who is chosen.

## Run it on your computer

You need an internet connection, because Three.js loads from a CDN.

**Windows:** install [Python](https://www.python.org/downloads/), then double-click `run_game.bat`.

**Mac or Linux:** run this in the project folder, then open http://localhost:8000

```
python3 -m http.server 8000
```

## Run the C++ version

`josephus.cpp` plays the same game as text in the terminal, using a linked-list `Queue<T>` template.

```
g++ -std=c++11 josephus.cpp -o josephus
./josephus
```

On Windows, run `josephus.exe` instead of `./josephus`.

## Files

| File | Purpose |
| --- | --- |
| `josephus_circle.html` | The whole game: graphics, logic and animation |
| `josephus.cpp` | Text-only C++ version of the game |
| `index.html` | Opens the game from the web link |
| `music.mp3` | Background music |
| `run_game.bat` | Starts the game on Windows |

## Use your own music

Replace `music.mp3`, then set `MUSIC_BPM` and `MUSIC_OFFSET` near the top of the script in `josephus_circle.html` so the sword clashes land on the beat.

## Built with

- [Three.js](https://threejs.org/) r128
- HTML, CSS and JavaScript

## Author

Muhammad Yahya
