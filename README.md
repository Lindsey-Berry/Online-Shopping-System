# Online Shopping System

## Overview

A C++ retail shopping system prototype demonstrating object-oriented programming, software architecture, and the practical implementation of seven software design patterns.

The application features a graphical user interface built using the native Windows API, a console-based interface, and an independent back-end testing framework. The system was designed with modularity, extensibility, and separation of concerns in mind.

## Features

- Four shopping departments: Books, Music, Software, and Video
- Customer transaction and department management
- Shopping cart and wish list management
- Automatic cart total calculations
- New product notification subscriptions
- Item-specific price reduction notifications
- Department bundle purchases
- Checkout and cart clearing
- Graphical and console-based interfaces
- Independent back-end testing

## Technologies and Technical Skills

- C++
- GUI programming with Windows API (Win32)
- Object-Oriented Programming (OOP)
- Standard Template Library (STL)
- Smart pointers and memory management
- Software design patterns
- UML class diagrams
- Software testing and debugging
- Microsoft Visual Studio
- Git and GitHub

## Software Architecture

The application implements seven design patterns to promote modularity, maintainability, and extensibility.

| Design Pattern | Implementation |
|---|---|
| Singleton | Maintains a single instance of the Store class. |
| Factory Method | Creates department-specific objects through dedicated factories. |
| Abstract Factory | Provides a common interface for creating shopping carts and wish lists. |
| Iterator | Supports sequential traversal of shopping list items. |
| Observer | Manages customer subscriptions and product notifications. |
| Composite | Groups individual products into purchasable department bundles. |
| Model-View-Controller (MVC) | Separates application data, presentation, and control logic. |

The architecture uses abstract classes, inheritance, polymorphism, encapsulation, and composition to organize responsibilities throughout the application.

## Building and Running

### Requirements

- Windows operating system
- Microsoft Visual Studio
- Desktop development with C++ workload
- C++17 or later recommended

### Build Instructions

1. Clone or download this repository.
2. Open the Visual Studio solution file.
3. Build the solution.
4. Run the application.

### Execution Modes

The application supports three execution modes through command-line arguments.

| Argument | Mode |
|---|---|
| None | Console interface |
| `--gui` | Graphical user interface |
| `--test` | Independent testing framework |

Command-line arguments can also be configured through Visual Studio under **Project Properties → Configuration Properties → Debugging → Command Arguments**.

## Testing

The application includes an independent testing framework containing 22 back-end test scenarios covering:

- Core class functionality
- Design pattern implementation
- Customer and department management
- Duplicate prevention
- Shopping cart and wish list operations
- Notification delivery
- Bundle pricing
- Transaction processing and checkout

All 22 test scenarios produced the expected results during development. Additional manual testing was conducted to verify graphical interface functionality.

## Design Documentation

UML class diagrams were developed and maintained throughout the project to document the system architecture, class relationships, and design pattern implementations.

The documentation includes a comprehensive class diagram and four detailed diagrams covering:

- Store and shopping model
- Factory patterns
- Observer, Iterator, and Composite patterns
- Model-View-Controller and graphical interface

## Project Background

This project was originally developed as a final project for a university software design course. It demonstrates the practical application of software engineering principles to a functional retail system prototype.
