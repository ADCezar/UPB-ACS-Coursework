# UPB ACS Coursework — Systems Engineering (Applied Informatics)

Selected laboratory work, simulations, and programming assignments completed during my Bachelor studies in **Systems Engineering (Applied Informatics)** at the **Faculty of Automatic Control and Computer Science (ACS), University Politehnica of Bucharest (2024–Present)**.

> **Note:** Major multi-module semester and personal projects are hosted in dedicated repositories (listed below), while this monorepo organizes standalone labs, algorithms, and coursework by academic year and subject.

---

## Repository Index

| Year | Course | Stack / Tools | Folder & Key Topics |
| :---: | :--- | :--- | :--- |
| **Year 1** | **Algorithm Design (PA)** | `C`, `Makefile` | [`year-1/algorithm-design-c/`](year-1/algorithm-design-c/) — Dynamic memory, histograms, Quicksort, singly linked lists, sentinel deque, binary trees (`lab-01` – `lab-06`, `practice-set-01`) |
| **Year 1** | **Applied Informatics 3 (IA3)** | `LaTeX`, `XML`, `DTD`, `JSON` | [`year-1/applied-informatics-3/`](year-1/applied-informatics-3/) — Technical paper in LaTeX (`latex-blockchain-paper`) and structured data modeling with XML/DTD validation & JSON (`xml-dtd-json-esports`) |
| **Year 2** | **Digital Electronics (ED)** | `MATLAB Live Script`, `Datasheets` | [`year-2/digital-electronics/`](year-2/digital-electronics/) — Series RC transient simulation (`lsim`) and TTL (`74LS02`) vs. CMOS (`74HC02`) NOR gate comparison & fan-out analysis |
| **Year 2** | **Numerical Methods (MN)** | `MATLAB` | [`year-2/numerical-methods-matlab/`](year-2/numerical-methods-matlab/) — Gaussian elimination (`G`, `GPP`, `GPC`), Cholesky/Crout LU & matrix inversion, QR/Householder & Iris classification, eigenvalues (Power/Inverse Power/QR), SVD image compression & Jacobi (`lab-02` – `lab-06`) |
| **Year 2** | **Object-Oriented Programming (POO)** | `C++11` / `C++17`, `Makefile` | [`year-2/oop-cpp/`](year-2/oop-cpp/) — Dynamic gradebook manager (`tema-1`), HeapSort & recursive lookahead farm optimizer (`tema-2`), and Double-BFS grid bot agent with manual 2D matrix Rule-of-Three memory management (`tema-3`) |
| **Year 3** | **Java Web Applications (AWJ)** | `Java`, `JUnit 5`, `Spring Boot`, `Thymeleaf`, `Maven` | [`year-3/java-web-applications/`](year-3/java-web-applications/) — Collections processing (`lab-03`), JUnit 5 unit testing (`lab-04`), `Comparable`/`Comparator` sorting (`lab-05`), and Spring Boot MVC form validation (`lab-06-spring-boot-student-teams`) |
| **Year 3** | **Modeling & Simulation (MS)** | `MATLAB`, `Simulink` | [`year-3/modeling-and-simulation/`](year-3/modeling-and-simulation/) — Operating-point trimming (`trim`), model linearization (`linmod`), state-space conversion, continuous-to-discrete ZOH discretization (`c2d`), and inverted pendulum models |
| **Year 3** | **Machine Learning Techniques (TIA)** | `Python`, `Jupyter`, `scikit-learn` | [`year-3/machine-learning/`](year-3/machine-learning/) — Non-linear classification benchmark comparing SVM (linear/RBF) and Gaussian Naive Bayes on a checkerboard dataset |

---

## Major Projects (Dedicated Repositories)

- **[Forest Explorer](https://github.com/ADCezar/Forest-Explorer)** *(Web Technologies Final Project)* — Geospatial web application for monitoring forest exploitation and deforestation risk zones ([Live Demo](https://adcezar.github.io/Forest-Explorer/)).
- **FitnessManager** *(Java Web Applications + Databases Joint Project)* — Full-stack Spring Boot 4 + PostgreSQL 17 + Docker gym management platform with native JDBC/SQL, dynamic RBAC, OpenPDF export, Mailpit, and JUnit/MockMvc tests *(dedicated repository)*.
- **[Smart Factory Quality Control](https://github.com/ADCezar/Smart-Factory-Quality-Control)** *(Machine Learning Techniques / TIA)* — Leakage-free `scikit-learn` ML pipeline with EDA, permutation importance, 9-model CV benchmark, and spline/polynomial feature engineering.
- **[IoT Smart Access Control System](https://github.com/ADCezar/ESP32-Smart-Access-Control)** *(Electrical Machines & Drives)* — ESP32 mechatronic smart door with dual servos, magnetic Reed switch validation, ultrasonic obstacle detection, and Blynk IoT integration.

---

## Quick Compile & Run Notes

### C Labs (`year-1/algorithm-design-c/`)
```bash
cd year-1/algorithm-design-c/lab-01-histograms
gcc *.c -o main && ./main
```

### C++ OOP Assignments (`year-2/oop-cpp/`)
```bash
cd year-2/oop-cpp/tema-3
make build
./arena < samples/sample_input.txt
```

### Java & Spring Boot (`year-3/java-web-applications/`)
- **Lab 4 (JUnit 5):** Open `lab-04-junit5-testing` in your IDE (or pass `junit-platform-console-standalone` on the classpath) to run `src/` and `test/`.
- **Lab 6 (Spring Boot):**
  ```bash
  cd year-3/java-web-applications/lab-06-spring-boot-student-teams
  ./mvnw spring-boot:run
  ```
  *(On Windows PowerShell: `.\mvnw.cmd spring-boot:run`.)*

### MATLAB & Simulink (`year-2/numerical-methods-matlab/`, `year-3/modeling-and-simulation/`)
Open the desired `.m`, `.mlx`, or `.slx` directory in MATLAB and run the test/driver scripts directly.
