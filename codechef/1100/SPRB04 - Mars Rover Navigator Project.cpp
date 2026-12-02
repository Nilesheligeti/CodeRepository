===FILENAME:demo/src/main/java/com/example/demo/controller/RoverController.java===
package com.example.demo.controller;

import com.example.demo.model.Rover;
import com.example.demo.service.RoverService;
import org.springframework.web.bind.annotation.*;

// TODO: How do we mark this class as a RESTful web controller that returns JSON?
@RestController
// TODO: How do we define the base URL path (e.g., /api) for all endpoints here?
@RequestMapping("/api")
public class RoverController {

    private final RoverService roverService;

    // Constructor Injection
    public RoverController(RoverService roverService) {
        // TODO: Initialize our dependency. How do we store the injected service?
        this.roverService = roverService;
    }

    // Endpoint: Get current status
    // TODO: Which HTTP method is best for retrieving data? Match the URL "/status".
    @GetMapping("/status")
    public Rover getStatus() {
        // TODO: Ask the service layer for the current state of the rover.
        return roverService.getRoverStatus();
    }

    // Endpoint: Send commands
    // TODO: Which HTTP method is appropriate for submitting commands? Match the URL "/move".
    @PostMapping("/move")
    public Rover moveRover(
        // TODO: How do we extract the 'commands' value from the URL query parameters?
        @RequestParam("commands") String commands
    ) {
        // TODO: Pass the commands string to the service layer to execute the logic.
        return roverService.processCommands(commands);
    }
    
    // Endpoint: Reset
    // TODO: Which HTTP method triggers an action like a reset? Match the URL "/reset".
    @PostMapping("/reset")
    public Rover resetRover() {
        // TODO: Call the service method that restores the rover to its starting point.
        return roverService.resetRover();
    }
}



===FILENAME:demo/src/main/java/com/example/demo/model/Rover.java===
package com.example.demo.model;

public class Rover {
    private int x;
    private int y;
    
    // "N" -> North, "E" -> East, "S" -> South, "W" -> West
    private String direction;

    // Default constructor: Set the starting state
    public Rover() {
        // TODO: Initialize x and y to 0, and direction to "N"
        this.x = 0;
        this.y =0;
        this.direction ="N";
    }

    // Parameterized constructor: Initialize with specific values
    public Rover(int x, int y, String direction) {
        // TODO: How do we store the incoming horizontal position into our class field?
        this.x = x;
        // TODO: How do we store the incoming vertical position?
        this.y = y;
        // TODO: How do we save the provided facing direction?
        this.direction = direction;
    }

    // Setters and Getters

    public int getX() {
        // TODO: What keyword sends the current X value back to the caller?
        return x; 
    }
    public void setX(int x) {
        // TODO: Update the internal X field with the new value provided
        this.x = x; 
    }

    public int getY() {
        // TODO: Retrieve the current Y coordinate
        return y; 
    }
    public void setY(int y) {
        // TODO: Update the internal Y field
        this.y = y; 
    }

    public String getDirection() {
        // TODO: Provide the current cardinal direction to the caller
        return direction; 
    }
    public void setDirection(String direction) {
        // TODO: Overwrite the old direction with the new one
        this.direction = direction; 
    }
}



===FILENAME:demo/src/main/java/com/example/demo/service/RoverService.java===
package com.example.demo.service;

import com.example.demo.model.Rover;
import org.springframework.stereotype.Service;

// TODO: Annotate this class to indicate it holds the business logic
@Service
public class RoverService {

    private final Rover rover;

    // Initialize the Rover when the service starts
    public RoverService() {
        // TODO: Instantiate the 'rover' object so it's not null
        this.rover = new Rover();;
    }

    // Processes a string of commands (e.g., "FFRFFL")
    public Rover processCommands(String commands) {
        // TODO: Iterate over each character in the command string
        for (char command : commands.toUpperCase().toCharArray()) {
            if (command == 'L') {
                // TODO: Call the helper method to turn the rover left
                turnLeft();
            } else if (command == 'R') {
                // TODO: Call the helper method to turn the rover right
                turnRight();   
            } else if (command == 'F') {
                // TODO: Call the helper method to move the rover forward
                moveForward();
            }
        }
        return rover;
    }

    // Retrieve the current status of the rover
    public Rover getRoverStatus() {
        return rover;
    }
    
    // Reset rover to starting position
    public Rover resetRover() {
        // TODO: Reset X and Y to the bottom-left origin (0,0)
        rover.setX(0);
        rover.setY(0);
        // TODO: Reset facing direction to default "N"
       rover.setDirection("N");

        return rover;
    }

    // Logic Methods:

    private void turnLeft() {
        // TODO: Update direction based on a 90-degree LEFT turn
        switch (rover.getDirection()) {
            case "N":
                rover.setDirection("W"); // North -> West
                break;
            case "W":
                rover.setDirection("S"); // West -> ?
                break;
            case "S":
                rover.setDirection("E"); // South -> ?
                break;
            case "E":
                rover.setDirection("N"); // East -> ?
                break;
        }
    }

    private void turnRight() {
        // TODO: Update direction based on a 90-degree RIGHT turn
        switch (rover.getDirection()) {
            case "N":
                rover.setDirection("E"); // North -> East
                break;
            case "E":
                rover.setDirection("S"); // East -> ?
                break;
            case "S":
                rover.setDirection("W"); // South -> ?
                break;
            case "W":
                rover.setDirection("N"); // West -> ?
                break;
        }
    }

    private void moveForward() {
        int currentX = rover.getX();
        int currentY = rover.getY();

        switch (rover.getDirection()) {
            case "N":
                // TODO: Facing North means moving UP the Y-axis.
                // Ensure we don't go past the top boundary (9).
                if (currentY < 9) {
                    rover.setY(currentY + 1);
                }
                break;
            case "S":
                // TODO: Facing South means moving DOWN the Y-axis.
                // Ensure we don't go below the bottom boundary (0).
                if (currentY > 0) {
                    rover.setY(currentY - 1);
                }
                break;
            case "E":
                // TODO: Facing East means moving RIGHT on the X-axis.
                // Ensure we don't go past the right boundary (9).
                if (currentX < 9) {
                    rover.setX(currentX + 1);
                }
                break;
            case "W":
                // TODO: Facing West means moving LEFT on the X-axis.
                // Ensure we don't go below the left boundary (0).
                if (currentX >0) {
                    rover.setX(currentX - 1);
                }
                break;
        }
    }
}


