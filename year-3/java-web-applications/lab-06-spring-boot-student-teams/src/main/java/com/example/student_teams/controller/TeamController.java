package com.example.student_teams.controller;

import org.springframework.stereotype.Controller;
import org.springframework.ui.Model;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestParam;

@Controller
public class TeamController {

    @GetMapping("/")
    public String index() {
        return "index";
    }

    @PostMapping("/calculate-teams")
    public String calculateTeams(
            @RequestParam(value = "totalStudents", defaultValue = "") String totalStudentsStr,
            @RequestParam(value = "studentsPerTeam", defaultValue = "") String studentsPerTeamStr,
            @RequestParam(value = "email", defaultValue = "") String email,
            @RequestParam(value = "password", defaultValue = "") String password,
            Model model) {

        boolean hasErrors = false;
        int totalStudents = 0;
        int studentsPerTeam = 0;

        try {
            totalStudents = Integer.parseInt(totalStudentsStr.trim());
            studentsPerTeam = Integer.parseInt(studentsPerTeamStr.trim());

            if (totalStudents <= 0 || studentsPerTeam <= 0) {
                model.addAttribute("numberError", "Introduceți numere strict pozitive (mai mari ca 0).");
                hasErrors = true;
            }
        } catch (NumberFormatException e) {
            model.addAttribute("numberError",
                    "Eroare: Câmpurile numerice nu pot fi goale și trebuie să conțină doar numere valide!");
            hasErrors = true;
        }

        int atIndex = email.indexOf("@");
        int roIndex = email.lastIndexOf(".ro");

        if (email.trim().isEmpty() || atIndex < 1 || roIndex < atIndex + 2 || !email.endsWith(".ro")) {
            model.addAttribute("emailError", "Email invalid. Format cerut: nume@domeniu.ro (nu poate fi gol).");
            hasErrors = true;
        }

        String passRegex = "^(?=.*[a-z])(?=.*[A-Z])(?=(?:.*\\d){4,})(?=.*[^a-zA-Z0-9]).+$";
        if (password.trim().isEmpty() || !password.matches(passRegex)) {
            model.addAttribute("passwordError",
                    "Parola trebuie să conțină minim o literă mică, o literă mare, 4 cifre și un caracter special.");
            hasErrors = true;
        }

        if (hasErrors) {
            model.addAttribute("totalStudents", totalStudentsStr);
            model.addAttribute("studentsPerTeam", studentsPerTeamStr);
            model.addAttribute("email", email);
            return "index";
        }

        if (studentsPerTeam > totalStudents) {
            model.addAttribute("echipaIncompleta",
                    "A fost formata o singura echipa incompleta formata din " + totalStudents + " studenti");
        } else {
            int numberOfTeams = totalStudents / studentsPerTeam;
            int studentsLeft = totalStudents % studentsPerTeam;

            model.addAttribute("numberOfTeams", numberOfTeams);
            model.addAttribute("studentsLeft", studentsLeft);
        }

        model.addAttribute("totalStudents", totalStudentsStr);
        model.addAttribute("studentsPerTeam", studentsPerTeamStr);
        model.addAttribute("email", email);

        return "index";
    }
}