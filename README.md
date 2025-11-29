# Computer Graphics Laboratory

Some code and resources I made for my Computer Graphics Laboratory paper for future use and reference...


## How to Compile and Execute

Make sure you have a gcc compiler installed. All code were tested on a Linux environment. WSL is preferable if you are using Windows.

Command for compiling the code, including the linkers

```bash
gcc file_name.c -o output_name -lGL -lGLU -lglut -lm
```

Command for executing the compiled code

```bash
./output_name
```

For installing the required libraries on Ubuntu, you can use the following command:

```bash
sudo apt update
sudo apt install build-essential freeglut3-dev mesa-utils
```

Check if OpenGL is working properly by running:

```bash
glxinfo | grep "OpenGL version"
```

If you see the OpenGL version information, it means OpenGL is set up correctly on your system.