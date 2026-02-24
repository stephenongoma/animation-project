# OpenGL Animation Assignment - C++

Two OpenGL animations in C++:
1. **bird.cpp** - Flapping bird animation
2. **walking.cpp** - Walking stick figure animation

## Requirements

- MinGW-w64 (g++ compiler)
- FreeGLUT library

Already installed via MSYS2!

## Compilation Instructions

### Compile Bird Animation:
```bash
g++ bird.cpp -o bird.exe -lfreeglut -lopengl32 -lglu32
```

### Compile Walking Stick Figure:
```bash
g++ walking.cpp -o walking.exe -lfreeglut -lopengl32 -lglu32
```

## Run the Programs

### Run Bird:
```bash
.\bird.exe
```

### Run Walking Stick Figure:
```bash
.\walking.exe
```

## What You'll See

**Bird Animation:**
- Blue bird in the center
- Wings flapping up and down
- Smooth 60 FPS animation
- White background

**Walking Stick Figure:**
- Stick figure walking across screen
- Arms and legs swinging naturally
- Body bouncing slightly
- Brown ground line

## Controls

- Close the window to exit
- Animations loop continuously

## File Structure

```
animation_project/
├── bird.cpp          (Bird flapping animation)
├── walking.cpp       (Stick figure walking)
├── bird.exe          (Compiled bird program)
└── walking.exe       (Compiled walking program)
```

## Troubleshooting

**"cannot find -lfreeglut":**
- Run: `pacman -S mingw-w64-x86_64-freeglut` in MSYS2

**"freeglut.dll not found":**
- Copy `C:\msys64\mingw64\bin\freeglut.dll` to same folder as .exe

**Compile errors:**
- Make sure you're in the correct directory
- Check that g++ is in PATH: `g++ --version`