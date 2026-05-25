# Data's Logger

### About
This library is a C-language logging library I wrote for the section titled “Writing a Logging Library” on the Logging System page of my “Data's Book on C” documentation.

### Features
- Supports INFO, DEBUG, TRACE, WARN, ERROR, and FATAL log levels, allowing all of them to be written using a single function.
- Logging can be performed both to the console and to a specified file.
- Displays logs in the console in colors based on the level.
- Performs logging within separate threads. This way, it does not burden the main program’s thread.
- Since it is asynchronous, the code varies across platforms. For this reason, it was coded to be platform-independent.
- The system runs through a single structure (dlogger).

### Page
[https://data35delete.github.io/Data-s-Book-on-C/Lessons/20%20C%20Log%20Sistemi.html](https://data35delete.github.io/Data-s-Book-on-C/Lessons/20%20C%20Log%20Sistemi.html)