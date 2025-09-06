# cpp-cmake-project

This project is a simple C++ application that demonstrates the use of CMake for building C++ projects. It consists of a main application file and utility functions.

## Project Structure

```
cpp-cmake-project
├── src
│   ├── main.cpp        # Entry point of the application
│   ├── utils.cpp       # Implementation of utility functions
│   └── utils.h         # Declaration of utility functions
├── CMakeLists.txt      # CMake configuration file
└── README.md           # Project documentation
```

## Building the Project

To build the project, follow these steps:

1. Ensure you have CMake installed on your system.
2. Open a terminal and navigate to the project directory.
3. Create a build directory:
   ```
   mkdir build
   cd build
   ```
4. Run CMake to configure the project:
   ```
   cmake ..
   ```
5. Build the project:
   ```
   make
   ```

## Running the Application

After building the project, you can run the application using the following command:

```
./your_executable_name
```

Replace `your_executable_name` with the actual name of the generated executable.

## Contributing

Feel free to contribute to this project by submitting issues or pull requests.