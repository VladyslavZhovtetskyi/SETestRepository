# Function Calculator: SRS

A console C++ program that builds a table of y(x) for formula No. 7 on an interval with a step. This wiki is its specification and shows how each requirement is checked.


## Contents

- [[Introduction|Introduction]]: purpose, definitions, formula, references
- [[Product|Product]]: what the program does and limits
- [[Requirements|Requirements]]: requirements grouped by user story
- [[Validations]]: non-functional requirements and checks
- [[Traceability|Traceability]]: user stories, requirements, sprints

## Status

| Story | Status |
|---|---|
| US-1, US-2 US-3, US-4| Done |
| US-5 | In progress |
| US-6 | Planned, Sprint 5 |

# Software Requirements Specification

**Product:** Function calculator 

**Author:** Zhotetskyi V. V., group KN-226e, NTU “KhPI”

**Version:** 1, November 2026



## 1. Purpose

This document defines the expected functionality of the Function Table Calculator. The customer relies on it for acceptance, while the developer uses it for building and testing the software. Every requirement is assigned an identifier and a verification method.

The product requirements mirror the user stories in the GitHub Product Backlog. Since each functional requirement below corresponds to a specific user story, both this document and the Scrum board share identical numbering.

### 1.1 Definitions

| Term | Meaning |
| --- | --- |
| x | the argument of the function |
| y | the value of the function of variant 7 for one x |
| x_start, x_end, step | the first value of x, the last value of x and the step between two values of x |
| n | the upper limit of the counters in the formula, a whole number |
| Result table | the list of pairs x and y for every x from start to end |
| User story | a requirement written as “As a …, I want …, so that …” |
| Story points (SP) | the relative size of a user story: 1, 2, 3, 5, etc |
| Priority | Low, Medium or High |


### 1.2 System overview

The Function Calculator is a console program in C++. It calculates the function for every x from x_start to x_end with the given step:

```
y = Σ (i = 0..n+3) Σ (j = 0..n) (i + x - j)²,                      if x < -2
y = Π (j = 1..n) (7x - j) - 6x * Σ (j = 0..n) ((j + 2) / j²),      if x ≥ -2
```

The formula is given with j = 0 in the second sum. The term with j = 0 has a zero denominator, so the program starts this sum from j = 1. This is a deviation from the formula, and it is the only one.

### 1.3 References

1. IEEE Std 830-1998. Recommended Practice for Software Requirements Specifications.
2. Melnyk K. Methodical recommendation to Software Engineering laboratory practice. NTU “KhPI”, 2026.
3. Zhotetskyi V. V reports of laboratory works 1–3, folder `docs/modeling`,  `docs\coding`, `docs\planing`.
4. Repository of the project on GitHub: https://github.com/VladislavZhovtetskiy/SETestRepository
5. Scrum board of the project on Github: https://github.com/users/VladislavZhovtetskiy/projects/15

### 2.1 Product perspective

This software operates as an independent, self-contained application. It functions on its own and is not integrated into any larger system.

| Interface | Description |
| --- | --- |
| System interfaces | None: the application operates independently as a standalone tool |
| User interfaces | An English-language console text menu where the user selects an action by entering its corresponding number and pressing Enter |
| Hardware interfaces | Standard keyboard input and monitor output handled via the terminal, with no direct hardware access. |
| Software interfaces | The C++ standard library |
| Communication interfaces | None: the program operates completely offline without network connectivity |
| Memory constraints | Minimal memory footprint: the application processes only the active data and outputs the table line by line |

### 2.2 Design constraints

**Operations.** The user starts the program, works in the main menu and leaves it with "Exit".

**Site adaptation requirements.** No installation or manual setup is needed to run the software.


### 2.3 Product functions

- Read and validate each input value entered from the keyboard.
- Calculate y for every x and show the result in console.
- Show the main menu.
- Leave the program with the "Exit" option.

### 2.4 User characteristics

The application is intended for students, teachers, and external users. Students and teachers understand the formula, neither math nor programming skills are necessary because the software performs all calculation on its own. Basic console is sufficient, and the program provides clear explanations for all values and errors.

### 2.5 Constraints, assumptions and dependencies

- n is a whole number greater than 1.
- Numbers are typed with a dot: 6.7, not 6,7.
- A C++14 or newer compiler is needed to build the program.
- The results are double precision numbers, shown with two decimal places.

## 3. Specific requirements

### 3.1 External interface requirements

| ID | Interface | Requirement |
| --- | --- | --- |
| EI-1 | Console | The program reads from the standard input and output |
| EI-2 | Hardware Interface | Standard keyboard for line-by-line input and monitor for console text output; no direct hardware access is required. |
| EI-3 | Software Interface | Relies solely on the C++14 or higher Standard Library without third-party dependencies, external databases.|
| EI-4 | Communication Interface | The application is completely self-contained and operates offline without network access. |

### 3.2 Functional requirements

Each functional requirement maps directly to a user story from the GitHub Scrum board: US-2 and US-3.

#### US-2: Design the calculator console interface (#5)

As a user, I want to navigate a clear console menu and receive helpful prompts and messages, so that I can easily control the program and understand every step.

Priority: High. Estimate: 2 SP. Status: Done

| ID | Requirement | Verification |
| --- | --- | --- |
| FR-1.1 | Upon startup, the application displays a welcome screen and presents the main menu with four numbered options: 1 (Enter data), 2 (Calculate), 3 (Clear data), and 4 (Exit). | Manual console check |
| FR-1.2 | If the user enters an invalid menu option: non-numeric text, empty line, or a number outside 1–4, the program displays a clear error message and reprints the menu. | Manual console check |
| FR-1.3 | Selecting option 3 resets all previously entered input parameters: x_start, x_end, step, n, and notifies the user that the data has been cleared. | Manual console check |
| FR-1.4 | Selecting option 2 before entering, or after clearing, input data is blocked; the program displays a warning instructing the user to enter data first. | Manual console check |
| FR-1.5 | Selecting option 4 terminates the application cleanly with exit code 0. | Manual console check |


#### US-3: Develop the piecewise expression over an interval (#22)

As a user, I want to input validated interval parameters and compute the piecewise function into a formatted table, so that I can analyze the results accurately without program crashes.

Priority: High. Estimate: 3 SP. Status: Done.

| ID | Requirement | Verification |
| --- | --- | --- |
| FR-2.1 | Selecting option 1 prompts the user sequentially for x_start, x_end, step, and n, reading an entire input line for each parameter. | Manual console check |
| FR-2.2 | Each input line must contain exactly one valid number; empty lines, alphabetic text, and trailing symbols (such as 3abc) are rejected with an explanatory message. | Manual console check |
| FR-2.3 | The parameter x_start accepts any valid real number. | Manual console check |
| FR-2.4 | The parameter x_end must be a real number strictly greater than x_start; values less than or equal to x_start are rejected. | Manual console check |
| FR-2.5 | The parameter step must be a real number strictly greater than 0; zero or negative values are rejected. | Manual console check |
| FR-2.6 | The parameter n must be an integer greater than 1; floating-point numbers (e.g., 2.5) or integers ≤ 1 are rejected. | Manual console check |
| FR-2.7 | If the user fails to enter a valid value within 5 consecutive attempts for any parameter, the program automatically assigns a fallback default and notifies the user. | Manual console check |
| FR-2.8 | Once all four parameters are accepted, the program displays a summary of the active input values before returning to the main menu. | Manual console check |
| FR-2.9 | Selecting option 2 with valid data evaluates y for every x starting from x_start up to x_end by adding step on each iteration, using the piecewise formula defined in Section 1.2. | Reference check: for x_start = -3, x_end = -1, step = 1, n = 2, outputs y = 105.00, 288.00, and 96.00  |
| FR-2.10 | The results are printed in a bordered ASCII table with two columns, formatting all numerical values to two decimal places. | Manual console check |

### 3.2.1 Detailed requirement specifications

The tables above give a short overview. Six requirements are specified below with the full set of parameters of the requirement template.

#### FR-1.2: Handling of an invalid menu choice

| Parameter | Value |
| --- | --- |
| Requirement ID | FR-1.2 |
| Requirement Type | Functional |
| Title | Handling of an invalid menu choice |
| Description | If the user enters anything other than 1, 2, 3 or 4 at the main menu prompt, the program shall display an error message and show the menu prompt again. |
| Priority | Medium |
| Source | US-2 (#5) |
| Rationale | A wrong key press must not stop the program or start a wrong action. |
| Preconditions | The main menu prompt is shown. |
| Inputs | Any text typed at the menu prompt. |
| Expected Result | The message "Please type 1, 2, 3 or 4" and the menu prompt again. |
| Acceptance Criteria | 1. The input 5 is rejected with the message.<br>2. The input abc is rejected with the message.<br>3. The input 0 is rejected with the message.<br>4. After the message, the menu prompt appears again and the program keeps running.<br>5. The data entered earlier does not change. |
| Dependencies | FR-1.1 |
| Status | Implemented |

#### FR-1.4: Calculation without data is blocked

| Parameter | Value |
| --- | --- |
| Requirement ID | FR-1.4 |
| Requirement Type | Functional |
| Title | Calculation without data is blocked |
| Description | The program shall not calculate the table if no input data is entered or the data was cleared, and shall instruct the user to enter the data first. |
| Priority | Medium |
| Source | US-2 (#5) |
| Rationale | A table cannot be built from missing values, so the user must be guided to enter them. |
| Preconditions | The program is running, and no data has been entered since the start or since option 3 (Clear data). |
| Inputs | Menu choice 2 (Calculate). |
| Expected Result | A warning message is shown, and the menu prompt appears again. |
| Acceptance Criteria | 1. Right after the х_start, choice 2 shows the warning and no table.<br>2. After option 3, choice 2 shows the same warning.<br>3. After the warning, the menu prompt appears again.<br>4. The program does not terminate. |
| Dependencies | FR-1.3, FR-2.1 |
| Status | Implemented |

#### FR-2.2: Each input line contains exactly one valid number

| Parameter | Value |
| --- | --- |
| Requirement ID | FR-2.2 |
| Requirement Type | Functional |
| Title | Each input line contains exactly one valid number |
| Description | When the program asks for x_start, x_end, step or n, it shall accept a line only if it contains exactly one number and nothing else. |
| Priority | High |
| Source | US-3 (#22) |
| Rationale | Text or extra symbols in a number field would give wrong or undefined results in the calculation. |
| Preconditions | The user selected option 1, and the program asks for one of the four parameters. |
| Inputs | One line of text typed by the user. |
| Expected Result | A valid number is accepted. Any other line is rejected with the message "Not a number, try again", and the program asks for the same parameter again. |
| Acceptance Criteria | 1. For x_start, the lines 3.5 and -1.5 are accepted.<br>2. The line abc is rejected.<br>3. The line 3abc is rejected.<br>4. The line 3 4 (two numbers) is rejected.<br>5. After a rejection, the same parameter is asked again, and the attempt counter grows (see FR-2.7). |
| Dependencies | FR-2.1, FR-2.7 |
| Status | Implemented |

#### FR-2.6: Validation of the parameter n

| Parameter | Value |
| --- | --- |
| Requirement ID | FR-2.6 |
| Requirement Type | Functional |
| Title | Validation of the parameter n |
| Description | The program shall accept n only as a whole number greater than 1. |
| Priority | High |
| Source | US-3 (#22) |
| Rationale | n is the upper limit of the counters in the formula (section 1.1), so it must be a whole number, and the project limits it to values greater than 1. |
| Preconditions | The program asks for n, the fourth parameter. |
| Inputs | One line typed by the user. |
| Expected Result | The value is accepted if it is a whole number greater than 1. Otherwise, the program shows a message and asks again. |
| Acceptance Criteria | 1. The values 2 and 10 are accepted.<br>2. The values 1, 0 and −3 are rejected with the message "Must be greater than 1, try again".<br>3. The value 2.5 is rejected with the message "Not a number, try again", because the line is not a single whole number.<br>4. After 5 failed attempts, the program assigns n = 4 (FR-2.7). |
| Dependencies | FR-2.2, FR-2.7 |
| Status | Implemented |

#### FR-2.7: Default values after repeated input errors

| Parameter | Value |
| --- | --- |
| Requirement ID | FR-2.7 |
| Requirement Type | Functional |
| Title | Default values after repeated input errors |
| Description | The program shall assign a default value to a parameter if the user fails to enter a valid value for it in 5 attempts, and shall notify the user. |
| Priority | Medium |
| Source | US-3 (#22) |
| Rationale | The user always gets a complete set of data and cannot be stuck in an endless input loop. |
| Preconditions | The user selected option 1 and is entering x_start, x_end, step or n. |
| Inputs | Invalid text or invalid values typed for one parameter. |
| Expected Result | The parameter gets its default value, a message shows this value, and the program continues with the next parameter. |
| Acceptance Criteria | 1. After each of the first four invalid attempts, the program shows the reason and asks again.<br>2. After the fifth invalid attempt, the program assigns the default: x_start = 8, x_end = start + 10, step = 2, n = 4.<br>3. The program shows a message with the assigned value and says that it can be changed with option 1.<br>4. The program does not terminate and continues with the next parameter. |
| Dependencies | FR-2.1–FR-2.6 |
| Status | Implemented |

#### FR-2.9: Calculation of the result table

| Parameter | Value |
| --- | --- |
| Requirement ID | FR-2.9 |
| Requirement Type | Functional |
| Title | Calculation of the result table |
| Description | The program shall evaluate y for every x from x_start to x_end with the given step, using the piecewise formula of section 1.2. |
| Priority | High |
| Source | US-3 (#22) |
| Rationale | The table of y(x) is the main purpose of the program. |
| Preconditions | The values of x_start, x_end, step and n are entered and valid (FR-2.1–FR-2.8), and the user selects option 2. |
| Inputs | x_start, x_end, step, n. |
| Expected Result | A table of pairs x and y. |
| Acceptance Criteria | 1. For x < −2, y is the double sum of (i + x − j)² for i = 0..n+3 and j = 0..n.<br>2. For x ≥ −2, y is the product of (7x − j) for j = 1..n, minus 6x multiplied by the sum of (j + 2) / j² for j = 1..n (the sum starts at j = 1, see section 1.2).<br>3. The value x = −2 is calculated by the second branch.<br>4. The first row has x = x_start. Every next x is the previous x plus step, and the last row has the largest x that does not exceed x_end.<br>5. For x_start = −3, x_end = −1, step = 1 and n = 2, the table shows y = 105.00, 288.00 and 96.00. |
| Dependencies | FR-2.1–FR-2.8, FR-2.10 |
| Status | Implemented |

### 3.3 Logical database requirements

The program does not use a database or external storage files. While running, it holds only the active session parameters in RAM:

| Field | Type | Meaning |
| --- | --- | --- |
| x_start | double | the start of x |
| x_end | double | the end of x |
| step | double | the step |
| n | int | the upper limit of the formula |

### 4.1 Software system attributes

Only the attributes that can be verified in this project are specified. The other typical attributes (maintainability, testability, security) are not specified here, because they cannot be checked in the current version. Maintainability and testability are addressed by the refactoring and the unit tests planned in US-6.

| ID | Attribute | Requirement | Verification |
| --- | --- | --- | --- |
| QA-1.1 | Reliability | The same input always gives the same results. A value that is invalid (text, or a number outside the allowed range) is rejected with a message, and the program does not stop. | Invalid and boundary input tests (section 3.4.1) |
| QA-1.2 | Usability | The interface shows a clear prompt for every parameter, rejects an invalid entry with an explanation, and uses a default value after 5 failed attempts. | Manual console walkthrough (section 3.4.1) |
| QA-1.3 | Availability | The program runs locally, uses no network and writes no files. | Check of the included headers (standard library only) and a run without a network connection |
| QA-1.4 | Portability | The program is written in standard C++14 and builds with `g++ -std=c++14` without errors. | Build with g++ on [your operating system] and on a second compiler [name] |

#### 4.1.1 Verification log

| № | Requirement | Input or action | Expected result | Result |
| --- | --- | --- | --- | --- |
| 1 | QA-1.1 | Menu choice abc | An error message, the menu appears again | Passed |
| 2 | QA-1.1 | Menu choice 5 | An error message, the menu appears again | Passed |
| 3 | QA-1.1 | x_start = abc | "Not a number, try again" | Passed |
| 4 | QA-1.1 | x_start = 3abc | Rejected, the same question again | Passed |
| 5 | QA-1.1 | x_start = 5, x_end = 3 | "Must be greater than 5, try again" | Passed |
| 6 | QA-1.1 | step = 0 | Rejected with a message | Passed |
| 7 | QA-1.1 | n = 1, then n = 2.5 | Both are rejected with a message | Passed |
| 8 | QA-1.1 | x_start = −3, x_end = −1, step = 1, n = 2, calculated twice | The same table both times: 105.00, 288.00, 96.00 | Passed |
| 9 | QA-1.2 | Five wrong values for x_start | The program assigns x_start = 8, tells the user and goes on | Passed |
| 10 | QA-1.3 | Check the headers and run with the network off | Only standard headers, the program works | Passed |
| 11 | QA-1.4 | `g++ -std=c++14` build | The program builds without errors  | Passed |


### 4.2 Environment characteristics

**Hardware.** Any standard desktop or laptop capable of running a C++ console executable.

**Peripherals.** Standard keyboard and display monitor, no other devices are required.

## 5. Traceability

### 5.1 Requirements traceability

Each requirement is linked to the user story it comes from, to the way it is verified, and to the sprint in which it was delivered.

| Requirement | User story | Verification | Sprint | Status |
|---|---|---|---|---|
| FR-1.1–FR-1.5 | US-2 (#5) | Manual console check | 2 | Done |
| FR-2.1–FR-2.8, FR-2.10 | US-3 (#22) | Manual console check | 2 | Done |
| FR-2.9 | US-3 (#22) | Reference check: 105.00, 288.00, 96.00 | 2 | Done |
| QA-1.1 | US-3 (#22) | Boundary and invalid input testing | 2 | Done |
| QA-1.3–QA-1.7 | US-4 (#10) | Architectural inspection, code review | 3 | Done |
| EI-1–EI-4 | US-2 (#5) | Architectural inspection | 2 | Done |
| SRS document | US-5 (#23) | Document review | 4 | In progress |
| Refactoring, exception handling, unit tests | US-6 (#27) | Unit tests (planned) | 5 | Product Backlog |

### 5.2 Backlog overview

Story points are assigned to user stories only. The table shows the planned and completed work per sprint.

| User story | GitHub issue | Tasks | Priority | SP | Sprint | Status |
|---|---|---|---|---|---|---|
| US-1 | #1 (#2, #3, #4) | Workflow and use-case models | Medium | 3 | 1 | Done |
| US-2 | #5 (#6, #8) | Console screens, interface messages | High | 2 | 2 | Done |
| US-3 | #22 (#7, #9) | C++ calculator, input validation | High | 3 | 2 | Done |
| US-4 | #10 (#11, #12, #13) | Repository setup, source publication, README and diagrams | High | 3 | 3 | Done |
| US-5 | #23 (#24, #25, #26) | SRS specification document | High | 3 | 4 | In progress |
| US-6 | #27 (#28, #29, #30) | Refactoring, exception handling, unit tests | Low | 5 | 5 | Product Backlog |

### 5.3 Priority and estimation scales

| Priority | Meaning | Criterion | Examples from the project |
| --- | --- | --- | --- |
| High | The main function does not work, or the work cannot be accepted, without it | Removing it breaks the calculation or the data input | FR-2.2 (one valid number per line), FR-2.6 (validation of n), FR-2.9 (calculation of the table) |
| Medium | It improves the program or the project, but the program still works without it | Removing it makes the program harder to use or to check | FR-1.2 (invalid menu choice), FR-1.4 (blocked calculation), FR-2.7 (default values), FR-2.10 (table format) |
| Low | It is desirable, but it does not affect the main function | Removing it changes nothing for the user | Refactoring into functions (US-6) |

### 5.4 Story point estimation

#### 5.4.1 Approach

In this project, a story point measures the size of a user story: how much work it needs, how complex it is and how many unknown parts it has. It does not measure hours. Story points are assigned to user stories only. Tasks have no points, but they are used to justify the estimate of their story.

The baseline of 1 SP is the smallest complete piece of work in the project: reading the assignment, analysing the formula and drawing one diagram, or publishing the source code to the repository. Both take about 45–60 minutes of focused work. Every other story is compared with this baseline and rounded to the scale 1, 2, 3, 5, 8.

#### 5.4.2 Estimates of the user stories

| User story | SP | Tasks that make up the story | Comparison with the baseline | Approximate effort |
| --- | --- | --- | --- | --- |
| US-1: Model the calculator workflow and use cases | 3 | Activity diagram, Use Case diagram, correction of use-case relationships | Two diagrams and one correction, about three times the baseline | 2–3 hours |
| US-2: Design the calculator console interface | 2 | Console screens, alignment of messages with the design | One design with its correction, about twice the baseline | 1.5–2 hours |
| US-3: Calculate the piecewise expression over an interval | 3 | C++ calculator and result table, input validation | Two branches of the formula, nested loops, a table and the validation of four parameters | 2–3 hours |
| US-4: Set up the repository and project documentation | 3 | Issues and milestones, source publication, README and diagrams | Three tasks of the baseline size | 2–3 hours |
| US-5: Specify the calculator requirements using an SRS document | 3 | SRS template and overview, functional and non-functional requirements, publication | One document in three steps | 2–3 hours |
| US-6: Refactor the calculator, implement exception handling and unit testing | 5 | Functions, exception handling, unit tests | Changes the structure of existing code and adds new tests | 4–5 hours |

#### 5.4.3 Velocity

The velocity of a sprint is the sum of the story points of its completed user stories.

| Sprint | User stories | Planned SP | Completed SP (velocity) |
| --- | --- | --- | --- |
| 1 | US-1 | 3 | 3 |
| 2 | US-2, US-3 | 5 | 5 |
| 3 | US-4 | 3 | 3 |
| 4 | US-5 | 3 | in progress |
| 5 | US-6 | 5 | planned |