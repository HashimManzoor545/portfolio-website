console.log("JavaScript is connected");

let paragraph = document.getElementById("status");

let button = document.getElementById("changeButton");

button.addEventListener("click", function() {
    paragraph.textContent = "Button clicked successfully";
});

// Student Information
const studentName = "Hashim";
let marks = 72;

const bonusMarks = 5;

console.log("Student name:", studentName);
console.log("Original Marks:", marks);

marks = marks + bonusMarks;

console.log("Updated Marks:", marks);

console.log(typeof studentName);
console.log(typeof marks);

console.log(marks >= 50);

// Grade Checking using conditions 
let studentMarks = 85;

if (studentMarks >= 80) {
    console.log("Grade A");
}
else if (studentMarks >= 70) {
    console.log("Grade B");
}
else if (studentMarks >= 60) {
    console.log("Grade C");
}
else if (studentMarks >= 50) {
    console.log("Grade D");
}
else {
    console.log("Grade F");
}

// Function
function checkResult(marks) {

    if (marks >= 50) {
        return "PASS";
    }
    else {
        return "FAIL";
    }

}

// Call the function
console.log(checkResult(75));
console.log(checkResult(35));


let studentMarksArray = [62, 75, 81, 49, 90];

// Displays  first value
console.log(studentMarksArray[0]);

// Displays third value
console.log(studentMarksArray[2]);

// Displays all marks using for loop
for (let i = 0; i < studentMarksArray.length; i++) {
    console.log(studentMarksArray[i]);
}

// Objects
let student = {
    name: "Sara",
    rollNumber: 101,
    marks: 85
};

// Displaying the  student information
console.log(student.name);
console.log(student.marks);


let jsonData = JSON.stringify(student);
console.log(jsonData);


let newStudent = JSON.parse(jsonData);

console.log(newStudent.rollNumber);


let firstInput = document.getElementById("firstMarks");

let secondInput = document.getElementById("secondMarks");

let addButton = document.getElementById("addButton");

let result = document.getElementById("total");

addButton.addEventListener("click", function() {

    let num1 = Number(firstInput.value);

    let num2 = Number(secondInput.value);

    let sum = num1 + num2;

    result.textContent = "Total Marks: " + sum;

});