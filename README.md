Library Management System (C++ + Python + PHP + MySQL)
Português
Sobre o projeto

Este projeto foi originalmente desenvolvido como parte da disciplina Advanced Programming Skills, durante o curso de Diploma of Information Technology na Academy of Interactive Technology (AIT), em Sydney.

Na sua versão inicial, o sistema consistia em uma aplicação em C++ com armazenamento em memória local, permitindo:

Cadastro de livros
Listagem do catálogo
Controle de disponibilidade
Empréstimo e devolução
Evolução do projeto

Com o objetivo de transformar o projeto acadêmico em algo mais próximo de um ambiente real de desenvolvimento, o sistema foi ampliado com:

Banco de dados (MySQL)
Criação de um banco de dados estruturado para persistência dos livros
Inclusão de campos como estoque, categoria e disponibilidade
API em PHP
Desenvolvimento de uma API para acesso aos dados
Comunicação entre o banco de dados e aplicações externas
Script em Python
Criação de um script para extração de dados via API
Conversão dos dados para CSV
Integração automática com o sistema em C++
Arquitetura

MySQL (dados)
↓
PHP API (backend)
↓
Python (integração / ETL)
↓
CSV
↓
C++ (aplicação principal)

Objetivo

Demonstrar a evolução de um sistema simples em C++ para uma arquitetura integrada, envolvendo múltiplas tecnologias e conceitos como:

Separação de responsabilidades
Persistência de dados
Integração entre linguagens
Automação de processos
Escalabilidade
Tecnologias utilizadas
C++
Python
PHP
MySQL
XAMPP
Como executar
1. Iniciar o XAMPP
Apache: ON
MySQL: ON
2. Executar o script Python

python scripts/import_books.py

3. Compilar o projeto C++

g++ booktest.cpp Bookclass.cpp -o livraria.exe

4. Executar

./livraria.exe

Testes

g++ tests/test_book_flow.cpp Bookclass.cpp -o test.exe
./test.exe

English
About the project

This project was originally developed as part of the Advanced Programming Skills course during the Diploma of Information Technology at the Academy of Interactive Technology (AIT), Sydney.

Initially, the system was a C++ application using local memory storage, providing:

Book registration
Catalog listing
Availability control
Borrow and return functionality
Project evolution

To transform the academic project into a more realistic system, it was expanded with:

Database (MySQL)
Structured database for persistent storage
Added fields such as stock, category, and availability
PHP API
API for data access
Enables communication between the database and external systems
Python script
Script to fetch data from the API
Converts data into CSV format
Automates integration with the C++ system
Architecture

MySQL (data)
↓
PHP API (backend)
↓
Python (integration / ETL)
↓
CSV
↓
C++ (main application)

Goal

Demonstrate the evolution of a simple C++ system into a multi-layer architecture involving:

Separation of concerns
Data persistence
Multi-language integration
Process automation
Scalability
Technologies
C++
Python
PHP
MySQL
XAMPP
How to run
1. Start XAMPP
Apache: ON
MySQL: ON
2. Run Python script

python scripts/import_books.py

3. Compile C++

g++ booktest.cpp Bookclass.cpp -o livraria.exe

4. Run

./livraria.exe

Tests

g++ tests/test_book_flow.cpp Bookclass.cpp -o test.exe
./test.exe

Future improvements
Administrative panel for managing books
Integration with external book APIs
Authentication system
Full backend implementation (REST API)
Migration to a fully database-driven system