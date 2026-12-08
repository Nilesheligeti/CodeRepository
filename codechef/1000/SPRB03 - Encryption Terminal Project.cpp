===FILENAME:demo/src/main/java/com/example/demo/controller/EncryptionController.java===
package com.example.demo.controller;

import com.example.demo.model.EncryptionResponse;
import com.example.demo.service.EncryptionService;
import org.springframework.web.bind.annotation.*;

// TODO: Add the annotation to mark this class as a REST Controller
@RestController
// TODO: Map this controller to the base path "/api"
@RequestMapping("/api")
public class EncryptionController {

    private final EncryptionService encryptionService;

    // 1. CONSTRUCTOR INJECTION
    public EncryptionController(EncryptionService encryptionService) {
        // TODO: Assign the passed service to the class field
        this.encryptionService = encryptionService;
    }

    // 2. ENCRYPT ENDPOINT
    // TODO: Map this method to handle GET requests at "/encrypt"
    @GetMapping("/encrypt")
    public EncryptionResponse encrypt(@RequestParam ("message") String message) {
        // TODO: Call the service's encrypt method
        String encrypted = encryptionService.encrypt(message);
        
        // TODO: Return a new EncryptionResponse object with message, encrypted text, and the string "encryption"
        return new EncryptionResponse(message, encrypted, "encryption");
    }

    // 3. DECRYPT ENDPOINT
    // TODO: Map this method to handle GET requests at "/decrypt"
    @GetMapping("/decrypt")
    public EncryptionResponse decrypt(@RequestParam ("message") String message) {
        // TODO: Call the service's decrypt method
        String decrypted = encryptionService.decrypt(message);
        
        // TODO: Return a new EncryptionResponse object with message, decrypted text, and the string "decryption"
        return new EncryptionResponse(message, decrypted, "decryption");
    }
}



===FILENAME:demo/src/main/java/com/example/demo/model/EncryptionResponse.java===
package com.example.demo.model;

public class EncryptionResponse {

    private String originalText;
    private String transformedText;
    private String operation; // "encrypt" or "decrypt"

    // 1. CONSTRUCTOR
    public EncryptionResponse(String originalText, String transformedText, String operation) {
        // TODO: Assign the constructor parameters to the class fields
        this.originalText = originalText;
        this.transformedText = transformedText;
        this.operation = operation;
    }

    // 2. GETTERS
    
    public String getOriginalText() { 
        // TODO: Return the original text field
        return originalText; 
    }

    public String getTransformedText() { 
        // TODO: Return the transformed text field
        return transformedText; 
    }

    public String getOperation() { 
        // TODO: Return the operation type (encrypt/decrypt)
        return operation; 
    }
}



===FILENAME:demo/src/main/java/com/example/demo/service/EncryptionService.java===
package com.example.demo.service;

import org.springframework.stereotype.Service;

// TODO: Annotate this class to indicate it's a service component in Spring
@Service
public class EncryptionService {

    // Secret key for scrambling
    private static final int SHIFT = 5;

    public String encrypt(String text) {
        // TODO: Call the process method with the text and the SHIFT constant
        String res=process(text,SHIFT);

        return res;
    }

    public String decrypt(String text) {
        /* TODO: Call the process method with the text. 
           To move backward by SHIFT, we move forward by (26 - SHIFT).
        */
        String res=process(text,26-SHIFT);
        return res;
    }

    private String process(String text, int shift) {
        StringBuilder result = new StringBuilder();

        // TODO: Convert the input text into a character array and loop through it
        for (char character : text.toCharArray()) {
            
            if (Character.isLetter(character)) {
                
                // TODO: Set the 'base' to 'a' if lowercase, or 'A' if uppercase
                char base = Character.isLowerCase(character) ? 'a' : 'A';
                
                /* TODO: Apply the Caesar Cipher formula:
                   1. Subtract the base from the character
                   2. Add the shift
                   3. Apply modulo 26 to stay within alphabet bounds
                   4. Add the base back to return to the correct ASCII range
                */
                char transformed = (char)((character - base + shift) % 26 + base);
                
                result.append(transformed);
            } else {
                // TODO: If it's not a letter (space, number, punctuation), 
                // just append it as it is
                result.append(character); 
            }
        }
        
        // TODO: Convert the StringBuilder back to a regular String and return it
        String str=result.toString();
        return str;
    }
}


