Million Yohannes
    811306543

    How To Compile:
    make

    How To Run:
    ./proj4.out input arguments


    Findings:

    SO, I made my own input files, which was a 10x10, and 100x100.

    With the 10 x 10 grid, I got basically 0 seconds for 1, 2, and three threads.

    With the 100x100 grid, I got 0.805956 seconds for 1 thread, 0.568194 seconds for 2 threads, and 0.551058 seconds for three threads.

    Thus, with both cases, two threads compiled faster than one thread, and three threads compiled faster than two threads.

    For the small grid however, the 10x10 grid, there was not much of a difference in seconds, so the amount of threads did not really affect the compilation time.
