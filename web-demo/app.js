const seeds = () => ({
  students: [
    { id: "ST01", name: "Aina Demo", age: 16, contact: "aina@example.test", active: true },
    { id: "ST02", name: "Daniel Demo", age: 17, contact: "daniel@example.test", active: true },
  ],
  tutors: [
    { id: "TU01", name: "Maya Demo", contact: "maya@example.test", active: true },
    { id: "TU02", name: "Ravi Demo", contact: "ravi@example.test", active: true },
  ],
  subjects: [
    { id: "MA16", name: "Mathematics", age: 16, fee: 85, time: "Mon · 4:00 PM", tutor: "TU01" },
    { id: "EN16", name: "English", age: 16, fee: 75, time: "Wed · 4:30 PM", tutor: "TU02" },
    { id: "SC16", name: "Science", age: 16, fee: 90, time: "Fri · 5:00 PM", tutor: "TU01" },
    { id: "MA17", name: "Additional Mathematics", age: 17, fee: 95, time: "Tue · 4:00 PM", tutor: "TU01" },
    { id: "EN17", name: "English", age: 17, fee: 75, time: "Thu · 4:30 PM", tutor: "TU02" },
  ],
  enrolments: [
    { student: "ST01", subject: "MA16", paid: false, feedback: "" },
    { student: "ST02", subject: "MA17", paid: true, feedback: "The practice questions helped me prepare." },
  ],
  payments: [],
});

const byId = (id) => document.getElementById(id);
const title = byId("screen-title");
const notice = byId("notice");
const output = byId("output");
const choices = byId("choices");
const form = byId("prompt");
const input = byId("command");
const label = byId("prompt-label");
const cancel = byId("cancel");
const tapLayout = matchMedia("(max-width: 700px), (pointer: coarse)");
const money = new Intl.NumberFormat("en-MY", { style: "currency", currency: "MYR" });
const capacity = 15;
let db = seeds();
let role = "main";
let account;
let options = [];
let entry;

const option = (label, run) => ({ label, run });
const course = (id) => db.subjects.find((item) => item.id === id);
const roster = (id) => db.enrolments.filter((item) => item.subject === id);
const enrolled = () => db.enrolments.filter((item) => item.student === account.id);
const back = (run = home) => option("Back", run);
const format = (value) => money.format(value);

function message(text, error = false) {
  notice.textContent = text;
  notice.dataset.error = String(error);
}

function menu(heading, items, records = [], status = "") {
  entry = undefined;
  options = items;
  byId("location").textContent = "centre / " + role;
  title.textContent = heading;
  message(status);
  output.replaceChildren();
  for (const [name, detail] of records) {
    const row = document.createElement("div");
    row.className = "record";
    const strong = document.createElement("strong");
    strong.textContent = name;
    const span = document.createElement("span");
    span.textContent = detail;
    row.append(strong, span);
    output.append(row);
  }
  choices.replaceChildren();
  items.forEach(({ label, run }, index) => {
    const row = document.createElement("li");
    const desktop = document.createElement("span");
    desktop.className = "desktop-choice";
    desktop.textContent = label;
    const button = document.createElement("button");
    button.type = "button";
    button.className = "choice-button";
    const number = document.createElement("span");
    number.textContent = String(index + 1).padStart(2, "0");
    number.setAttribute("aria-hidden", "true");
    button.append(number, document.createTextNode(label));
    button.addEventListener("click", () => run());
    row.append(desktop, button);
    choices.append(row);
  });
  configurePrompt("menu", "Enter an option", "numeric");
  if (tapLayout.matches) title.focus();
  else input.focus();
}

function configurePrompt(mode, prompt, inputMode) {
  form.dataset.mode = mode;
  label.textContent = prompt;
  input.value = "";
  input.inputMode = inputMode;
  input.maxLength = mode === "menu" ? 8 : 180;
  cancel.hidden = mode === "menu";
}

function ask(heading, fields, done, goBack) {
  menu(heading, []);
  const values = [];
  function next() {
    const field = fields[values.length];
    entry = {
      goBack,
      submit(value) {
        const error = field.validate?.(value);
        if (error) return message(error, true);
        values.push(value);
        if (values.length === fields.length) done(...values);
        else next();
      },
    };
    message("");
    configurePrompt("text", field.prompt, field.mode ?? "text");
    if (!tapLayout.matches) input.focus();
  }
  next();
}

form.addEventListener("submit", (event) => {
  event.preventDefault();
  const value = input.value.trim();
  if (entry) {
    if (value.toLowerCase() === "back") return entry.goBack();
    if (!value) return message("Enter a value or type back.", true);
    entry.submit(value);
    return;
  }
  const selected = /^\d+$/.test(value) && options[Number(value) - 1];
  if (!selected) {
    message("Enter a number from 1 to " + options.length + ".", true);
    input.select();
    return;
  }
  selected.run();
});
cancel.addEventListener("click", () => entry?.goBack());

function main(status = "") {
  role = "main";
  account = undefined;
  menu("Main menu", [
    option("Sign in as student", () => signIn("student")),
    option("Sign in as tutor", () => signIn("tutor")),
    option("Open admin console", () => { role = "admin"; home(); }),
    option("Register a student or tutor", registerMenu),
  ], [], status);
}

function signIn(kind) {
  const people = kind === "student" ? db.students : db.tutors;
  const items = people.filter((person) => person.active).map((person) => option(
    person.id + " · " + person.name,
    () => { role = kind; account = person; home(); },
  ));
  menu("Select a demo " + kind, [...items, back(main)], [], items.length ? "" : "No active accounts.");
}

function registerMenu(status = "") {
  menu("Register an account", [
    option("Student", () => register("student")),
    option("Tutor", () => register("tutor")),
    back(main),
  ], [], status);
}

const nameField = (prompt) => ({ prompt, validate: (value) => value.length > 60 ? "Use 60 characters or fewer." : "" });
const ageField = { prompt: "Age group (16 or 17)", mode: "numeric", validate: (value) => /^(16|17)$/.test(value) ? "" : "Choose age 16 or 17." };
const contactField = { prompt: "Sample contact", validate: (value) => value.length > 100 ? "Use 100 characters or fewer." : "" };

function register(kind) {
  const fields = [nameField("Sample name"), contactField];
  if (kind === "student") fields.push(ageField);
  ask("Register " + kind, fields, (name, contact, age) => {
    const people = kind === "student" ? db.students : db.tutors;
    const prefix = kind === "student" ? "ST" : "TU";
    people.push({ id: prefix + String(people.length + 1).padStart(2, "0"), name, contact, age: Number(age), active: true });
    registerMenu(name + " registered.");
  }, registerMenu);
}

function profile() {
  menu("Profile", [option("Update contact", () => ask("Update contact", [contactField], (contact) => {
    account.contact = contact;
    profile();
  }, profile)), back()], [[account.name, account.id + " · " + account.contact]]);
}

function home(status = "") {
  const logout = option("Log out", () => main());
  if (role === "student") {
    menu("Student menu", [
      option("View or edit profile", profile),
      option("View timetable", timetable),
      option("Enrol in a subject", enrol),
      option("Fees and payments", fees),
      option("Leave subject feedback", feedback),
      option("Withdraw from a subject", withdraw),
      logout,
    ], [[account.name, account.id + " · Age " + account.age]], status);
  } else if (role === "tutor") {
    menu("Tutor menu", [option("View or edit profile", profile), option("View classes and feedback", () => classes(db.subjects.filter((subject) => subject.tutor === account.id))), logout], [[account.name, account.id]], status);
  } else {
    menu("Admin menu", [option("Manage accounts", accounts), option("Manage subjects", subjects), option("Review class feedback", () => classes(db.subjects)), logout], [], status);
  }
}

function timetable() {
  const records = enrolled().map((item) => {
    const subject = course(item.subject);
    const tutor = db.tutors.find((person) => person.id === subject.tutor);
    return [subject.name, subject.time + " · " + (tutor?.active ? tutor.name : "Tutor unassigned") + " · " + (item.paid ? "Paid" : "Unpaid")];
  });
  menu("My timetable", [back()], records, records.length ? "" : "No enrolments yet.");
}

function enrol(status = "") {
  const available = db.subjects.filter((subject) => subject.age === account.age && !enrolled().some((item) => item.subject === subject.id) && roster(subject.id).length < capacity);
  menu("Enrol in a subject", [...available.map((subject) => option(
    subject.name + " · " + format(subject.fee) + " · " + (capacity - roster(subject.id).length) + " seats",
    () => {
      db.enrolments.push({ student: account.id, subject: subject.id, paid: false, feedback: "" });
      enrol("Enrolled in " + subject.name + ".");
    },
  )), back()], [], status || (available.length ? "" : "No eligible subjects with open seats."));
}

function fees(status = "") {
  const unpaid = enrolled().filter((item) => !item.paid);
  const total = unpaid.reduce((sum, item) => sum + course(item.subject).fee, 0);
  const records = [
    ["Total due", format(total)],
    ...unpaid.map((item) => [course(item.subject).name, format(course(item.subject).fee) + " · Unpaid"]),
    ...db.payments.filter((item) => item.student === account.id).map((item) => ["Simulated receipt " + item.id, format(item.total) + " · " + item.count + " subject(s)"]),
  ];
  const items = unpaid.length ? [option("Simulate payment of " + format(total), () => {
    menu("Confirm payment", [option("Confirm simulation", () => {
      unpaid.forEach((item) => { item.paid = true; });
      db.payments.push({ id: db.payments.length + 1, student: account.id, total, count: unpaid.length });
      fees("Simulated payment recorded.");
    }), back(() => fees())], [["Payment", format(total)]]);
  })] : [];
  menu("Fees and payments", [...items, back()], records, status);
}

function feedback(status = "") {
  const items = enrolled().map((item) => option(course(item.subject).name, () => {
    ask("Feedback for " + course(item.subject).name, [{ prompt: "Enter feedback (up to 180 characters)" }], (value) => {
      item.feedback = value;
      feedback("Feedback saved.");
    }, () => feedback());
  }));
  menu("Subject feedback", [...items, back()], [], status || (items.length ? "" : "Enrol in a subject first."));
}

function withdraw(status = "") {
  const items = enrolled().map((item) => option(course(item.subject).name, () => {
    menu("Confirm withdrawal", [
      option("Withdraw from " + course(item.subject).name, () => {
        db.enrolments = db.enrolments.filter((record) => record !== item);
        withdraw("Enrolment removed.");
      }),
      back(() => withdraw()),
    ]);
  }));
  menu("Withdraw from a subject", [...items, back()], [], status || (items.length ? "" : "No enrolments to withdraw."));
}

function classes(list) {
  const items = list.map((subject) => option(subject.name + " · Age " + subject.age, () => {
    const records = roster(subject.id).map((item) => [
      db.students.find((person) => person.id === item.student).name,
      item.feedback || "No feedback submitted.",
    ]);
    menu(subject.name, [back(() => classes(list))], records, records.length + " of " + capacity + " seats filled.");
  }));
  menu("Classes and feedback", [...items, back()], [], items.length ? "" : "No assigned classes.");
}

function accounts(status = "") {
  const items = [...db.students, ...db.tutors].map((person) => option(
    person.id + " · " + person.name + " · " + (person.active ? "Active" : "Inactive"),
    () => menu(person.name, [
      option(person.active ? "Deactivate account" : "Reactivate account", () => {
        person.active = !person.active;
        accounts("Account status updated.");
      }),
      back(() => accounts()),
    ]),
  ));
  menu("Manage accounts", [...items, back()], [], status);
}

function subjects(status = "") {
  const items = db.subjects.map((subject) => option(subject.name + " · Age " + subject.age, () => {
    menu(subject.name, [
      option("Assign tutor", () => assignTutor(subject)),
      option("Remove subject", () => menu("Confirm subject removal", [
        option("Remove " + subject.name, () => {
          db.subjects = db.subjects.filter((record) => record !== subject);
          db.enrolments = db.enrolments.filter((item) => item.subject !== subject.id);
          subjects("Subject and its enrolments removed.");
        }),
        back(() => subjects()),
      ], [["Affected enrolments", String(roster(subject.id).length)]])),
      back(() => subjects()),
    ], [["Class details", subject.time + " · " + format(subject.fee) + " · " + roster(subject.id).length + " of " + capacity]]);
  }));
  menu("Manage subjects", [option("Add subject", addSubject), ...items, back()], [], status);
}

function assignTutor(subject, isNew = false) {
  const items = db.tutors.filter((person) => person.active).map((person) => option(person.name, () => {
    subject.tutor = person.id;
    if (isNew) db.subjects.push(subject);
    subjects(isNew ? "Subject added." : "Tutor assigned.");
  }));
  if (isNew) items.push(option("Leave tutor unassigned", () => {
    db.subjects.push(subject);
    subjects("Subject added.");
  }));
  menu("Assign tutor", [...items, back(() => subjects())], [], items.length ? "" : "No active tutors.");
}

function addSubject() {
  const feeField = {
    prompt: "Fee in MYR", mode: "decimal",
    validate: (value) => /^\d{1,4}(\.\d{1,2})?$/.test(value) && Number(value) > 0 ? "" : "Enter a positive amount up to 9999.99.",
  };
  ask("Add subject", [nameField("Subject name"), ageField, feeField, nameField("Lesson day and time")], (name, age, fee, time) => {
    assignTutor({ id: crypto.randomUUID(), name, age: Number(age), fee: Number(fee), time, tutor: null }, true);
  }, () => subjects());
}

byId("reset").addEventListener("click", () => {
  menu("Reset demo", [option("Reset all demo records", () => {
    db = seeds();
    main("Demo records restored.");
  }), option("Cancel and return to main menu", () => main())]);
});

main();
