# 🩺 DiaWell — Diabetes Wellness Platform

## 🚀 Overview

DiaWell is a **C++-based diabetes wellness platform** designed to simulate a real-world health management system. It enables users to track blood glucose levels, calculate insulin dosage, monitor diet, and analyze health trends through a structured and interactive terminal interface.

🔹 Built using **Object-Oriented Programming (OOP)** principles  
🔹 Focused on **real-world healthcare problem-solving**  
🔹 Designed for future **full-stack web scalability**

---

## 💡 Key Highlights

- Developed a **modular healthcare system** using OOP in C++  
- Implemented a **clinical-style insulin dosage calculator** with safety constraints  
- Designed a **multi-file data storage system** for modularity  
- Built a **rule-based AI chatbot (DiaBot)** for diabetes guidance  
- Simulated a **real-world patient monitoring system**

---

## 🛠️ Tech Stack

- **Language:** C++ (C++17)  
- **Concepts:** OOP, File Handling, Exception Handling  
- **Storage:** Multi-file CSV/Text-based system  
- **UI:** ANSI Terminal UI (Color + Unicode)

---

## 🖥️ Screenshots

![Login Dashboard](https://github.com/SomyaJain05/DiaWell/blob/main/login%20dashboard.png)
![Admin Login](https://github.com/SomyaJain05/DiaWell/blob/main/Admin%20login.png)  
![User Login](https://github.com/SomyaJain05/DiaWell/blob/main/user%20login.png)  
![Patient Dashboard](https://github.com/SomyaJain05/DiaWell/blob/main/Patient%20dashboard.png)
![Insulin Calculator](https://github.com/SomyaJain05/DiaWell/blob/main/Insulin%20Dosage%20calculator.png)  
![Insulin Dosage Calculation](https://github.com/SomyaJain05/DiaWell/blob/main/Insulin%20dosage%20calculation.png)

---

## 🖥️ Features

| Feature | Description |
|--------|------------|
| User Authentication | Secure login & registration system |
| Admin Panel | View and manage all user data |
| Blood Glucose Tracker | Log readings with alerts & trend analysis |
| Insulin Calculator | Dose calculation with safety logic |
| Diet Tracker | Track meals and carbohydrate intake |
| Symptom Tracker | Monitor symptoms over time |
| Sleep & Hydration | Analyze sleep patterns and water intake |
| Family History | Store hereditary medical data |
| AI Chatbot (DiaBot) | Rule-based chatbot for diabetes guidance |
| Health Summary | Aggregated user health report |

---

## 📁 Project Structure
diawell/
├── main.cpp
├── README.md
│
├── data/
│ ├── users.csv
│ ├── blood_sugar.csv
│ ├── diet.csv
│ ├── symptoms.csv
│ ├── sleep_hydration.csv
│ └── family_history.csv
│
└── screenshots/
├── login dashboard.png
├── Admin login.png
├── user login.png
├── Patient dashboard.png
├── Insulin Dosage calculator.png
└── Insulin dosage calculation.png

---
## ⚙️ How to Run

### Requirements
- C++ compiler (C++17 supported)
- Terminal with ANSI color support

### Linux / macOS
g++ -std=c++17 -o diawell main.cpp
./diawell
Windows (MinGW)
g++ -std=c++17 -o diawell.exe main.cpp
diawell.exe

🔐 Login Credentials
User
Create a new account from the interface
Admin
Username: admin
Password: Admin@DiaWell2025
📊 Data Storage

DiaWell uses a multi-file storage system, where each module manages its own data file:

users.csv → user credentials
blood_sugar.csv → glucose readings
diet.csv → meal and carb tracking
symptoms.csv → symptom logs
sleep_hydration.csv → sleep & hydration data
family_history.csv → hereditary records

✔ Improves modularity
✔ Easier debugging
✔ Scalable for database migration

🧠 OOP Design

The system is built using core OOP principles:

Inheritance — shared base class for trackers
Polymorphism — logData() behaves differently across modules
Encapsulation — each class manages its own data
Exception Handling — used for alerts and validations
🚀 Future Scope
Convert into a full-stack web application
Build REST API backend
Develop React-based frontend dashboard
Integrate SQLite/PostgreSQL database
Add data visualization (charts & analytics)
⚠️ Disclaimer

DiaWell is intended for educational and personal tracking purposes only. It is not a certified medical tool. Always consult a healthcare professional before making medical decisions.

👩‍💻 Author

Somya Jain
📧 somyajain1016@gmail.com

🔗 https://github.com/SomyaJain05
