

\# Abstract Syntax Tree (AST) Generator



\## Project Overview



The Abstract Syntax Tree Generator is a Compiler Design

PBL project developed using the C programming language.

It generates an Abstract Syntax Tree from arithmetic

expressions using the recursive descent parsing technique.



The project demonstrates how a compiler analyzes arithmetic

expressions while maintaining operator precedence and

associativity.



\## Objectives



\- To understand the concept of Abstract Syntax Trees.

\- To implement recursive descent parsing.

\- To understand operator precedence and associativity.

\- To visualize the hierarchical structure of expressions.

\- To understand syntax analysis in Compiler Design.



\## Features



\- Supports addition, subtraction, multiplication and division.

\- Supports identifiers and integer operands.

\- Supports expressions containing parentheses.

\- Automatically handles operator precedence.

\- Displays the AST in the terminal.

\- Generates a Graphviz DOT file.

\- Supports graphical visualization using Graphviz.

\- Detects certain invalid arithmetic expressions.

\- Performs dynamic memory allocation and deallocation.



\## Technologies Used



\- Programming Language: C

\- Code Editor: Visual Studio Code

\- Compiler: GCC

\- Visualization Tool: Graphviz

\- Version Control: Git and GitHub



\## How to Run the Project



\### 1. Clone the Repository



```bash

git clone https://github.com/Souvik0315/Abstract-Syntax-Tree-Generator.git

```



\### 2. Open the Project Directory



```bash

cd Abstract-Syntax-Tree-Generator

```



\### 3. Compile the Program



```bash

gcc CD.c -o CD.exe

```



\### 4. Execute the Program



```cmd

CD.exe

```



\## Sample Input



```text

a+b\*c

```



\## Sample Output



```text

=====================================

&#x20; ABSTRACT SYNTAX TREE GENERATOR

=====================================



Enter an expression: a+b\*c



AST in terminal:



&#x20;       c

&#x20;   \*

&#x20;       b

\+

&#x20;   a



AST DOT file created successfully: ast.dot

Use Graphviz to convert ast.dot into a PNG image.

```



\## Abstract Syntax Tree Representation



```text

&#x20;       +

&#x20;      / \\

&#x20;     a   \*

&#x20;        / \\

&#x20;       b   c

```



\## Graphical Visualization



Install Graphviz and execute the following command:



```bash

dot -Tpng ast.dot -o ast.png

```



This generates a graphical representation of the

Abstract Syntax Tree in PNG format.



\## Applications



\- Compiler Design

\- Syntax Analysis

\- Expression Parsing

\- Intermediate Code Generation

\- Code Optimization

\- Programming Language Development



\## Conclusion



This project successfully demonstrates the generation

of an Abstract Syntax Tree using recursive descent parsing.

It provides a practical understanding of syntax analysis,

operator precedence and hierarchical representation of

arithmetic expressions in Compiler Design.



\## Academic Details



\- Course: B.Tech in Computer Science and Engineering

\- Subject: Compiler Design

\- Project Type: Project Based Learning (PBL)



\## Developed By



Somnath Das



\## GitHub Repository



https://github.com/Souvik0315/Abstract-Syntax-Tree-Generator



