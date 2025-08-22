import os

def load_grades():
    students = []
    try:
        with open("grades.txt", "r") as file:
            for line in file:
                name, grades_str, avg = line.strip().split("|")
                grades = {}
                for pair in grades_str.split(","):
                    subject, score = pair.split(":")
                    grades[subject] = float(score)
                students.append({"name": name, "grades": grades, "average": float(avg)})
    except FileNotFoundError:
        pass  # No existing file
    return students

def save_grades(students):
    with open("grades.txt", "w") as file:
        for student in students:
            grades_str = ",".join([f"{k}:{v}" for k, v in student["grades"].items()])
            file.write(f"{student['name']}|{grades_str}|{student['average']}\n")

def calculate_class_average(students):
    if not students:
        return 0
    total_average = sum(student["average"] for student in students)
    return total_average / len(students)

def add_student(students):
    name = input("Enter student name: ").strip()
    
    # Check for duplicates
    if any(student["name"].lower() == name.lower() for student in students):
        print("Error: Student already exists!")
        return

    grades = {}
    subjects = ["Math", "Science", "History"]  # Predefined subjects

    # Collect grades with validation
    for subject in subjects:
        while True:
            try:
                grade = float(input(f"Enter {subject} grade (0-100): "))
                if 0 <= grade <= 100:
                    grades[subject] = grade
                    break
                else:
                    print("Grade must be between 0 and 100.")
            except ValueError:
                print("Invalid input. Enter a number.")

    # Calculate average
    average = sum(grades.values()) / len(grades)
    students.append({"name": name, "grades": grades, "average": average})
    print("Student added!")

def view_all_students(students):
    print("\nName | Math | Science | History | Average")
    print("--------------------------------------------")
    for student in students:
        grades_str = " | ".join(str(student["grades"].get(subject, "-")) for subject in ["Math", "Science", "History"])
        print(f"{student['name']} | {grades_str} | {student['average']:.2f}")

def update_grades(students):
    name = input("Enter the name of the student whose grades you want to update: ").strip()
    for student in students:
        if student["name"].lower() == name.lower():
            for subject in student["grades"].keys():
                while True:
                    try:
                        grade = float(input(f"Enter new {subject} grade (0-100): "))
                        if 0 <= grade <= 100:
                            student["grades"][subject] = grade
                            # Recalculate average
                            student["average"] = sum(student["grades"].values()) / len(student["grades"])
                            print("Grade updated!")
                            return
                        else:
                            print("Grade must be between 0 and 100.")
                    except ValueError:
                        print("Invalid input. Enter a number.")
    print("Error: Student not found!")

def main():
    students = load_grades()
    while True:
        print("\nGrade Tracker --------------")
        print("1. Add Student")
        print("2. View All Students")
        print("3. Update Grades")
        print("4. Calculate Class Average")
        print("5. Save and Exit")
        
        choice = input("Enter your choice: ")
        if choice == '1':
            add_student(students)
        elif choice == '2':
            view_all_students(students)
        elif choice == '3':
            update_grades(students)
        elif choice == '4':
            class_avg = calculate_class_average(students)
            print(f"Class Average: {class_avg:.2f}")
        elif choice == '5':
            save_grades(students)
            print("Records saved. Exiting...")
            break
        else:
            print("Invalid choice. Please try again.")

if __name__ == "__main__":
    main()
