===FILENAME:demo/src/main/java/com/example/demo/controller/UrlController.java===
package com.example.demo.controller;

import com.example.demo.model.UrlRequest;
import com.example.demo.service.UrlService;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;
import java.net.URI;
import java.util.Collections;
import java.util.Map;

@RestController
public class UrlController {

    private final UrlService urlService;

    // Constructor Injection
    public UrlController(UrlService urlService) {
        // TODO: Assign the injected UrlService to the class field
        this.urlService = urlService;
    }

    // POST: Create Short URL
    @PostMapping("/api/shorten")
    public ResponseEntity<Map<String, String>> shortenUrl(@RequestBody UrlRequest request) {

        // TODO: Call the service to generate the short code using the original URL from the request
        String shortCode = urlService.shortenUrl(request.getOriginalUrl());
        
        // TODO: Return the short code as a JSON map (Key: "shortCode", Value: variable shortCode)
        return ResponseEntity.ok(Collections.singletonMap("shortCode", shortCode));
    }

    // GET: Redirect to Original URL
    @GetMapping("/{shortCode}")
    public ResponseEntity<Void> redirectToOriginal(@PathVariable("shortCode") String shortCode) {

        // TODO: Retrieve the original URL from the service using the shortCode
        String originalUrl = urlService.getOriginalUrl(shortCode);

        // Check if the URL exists
        if (originalUrl == null) {
            // If URL not found, return 404 Not Found
            return ResponseEntity.notFound().build();
        }

        // TODO: Create a Redirect Response (HTTP 302)
        // Hint: Use URI.create() to convert the string URL to a URI object
        return ResponseEntity.status(302)
                .location(URI.create(originalUrl))
                .build();
    }
}



===FILENAME:demo/src/main/java/com/example/demo/model/UrlRequest.java===
package com.example.demo.model;

public class UrlRequest {

    private String originalUrl;

    // Needed to convert JSON to Object
    public UrlRequest() {}

    // 1. PARAMETERIZED CONSTRUCTOR
    // TODO: Assign the passed parameter to the class field
    public UrlRequest(String originalUrl) {
        this.originalUrl = originalUrl;
    }

    // 2. GETTERS AND SETTERS

    // OriginalUrl Getter
    public String getOriginalUrl() {
        // TODO: Return the originalUrl
        return originalUrl;
    }

    // OriginalUrl Setter
    public void setOriginalUrl(String originalUrl) {
        // TODO: Update the originalUrl field
        this.originalUrl = originalUrl;
    }
}



===FILENAME:demo/src/main/java/com/example/demo/repository/UrlRepository.java===
package com.example.demo.repository;

import org.springframework.stereotype.Repository;
import java.util.HashMap;
import java.util.Map;

// TODO: Annotate the class to indicate it's a repository
@Repository
public class UrlRepository {

    // In-memory storage for URL mappings
    private final Map<String, String> urlStore = new HashMap<>();

    // Method: To Save URL
    public void saveUrl(String shortCode, String originalUrl) {
        // TODO: Store the data in the map (Key = shortCode, Value = originalUrl)
        urlStore.put(shortCode,originalUrl);
    }

    // Method: To Retrieve Original URL
    public String getOriginalUrl(String shortCode) {
        // TODO: Retrieve the value using the shortCode key
        return urlStore.get(shortCode);
    }

    // Method: To Check if Short Code Exists
    public boolean exists(String shortCode) {

       
        // TODO: Check if the map contains the shortCode key
        return urlStore.containsKey(shortCode);
    }
    
    // Method: To Get All URL Mappings
    public Map<String, String> getAllUrls() {
        // TODO: Return the entire map
        return urlStore;
    }
}



===FILENAME:demo/src/main/java/com/example/demo/service/UrlService.java===
package com.example.demo.service;

import com.example.demo.repository.UrlRepository;
import org.springframework.stereotype.Service;
import org.springframework.util.DigestUtils;

// TODO: Annotate the class to indicate it's a service
@Service
public class UrlService {

    private final UrlRepository urlRepository;

    // Constructor Injection
    public UrlService(UrlRepository urlRepository) {
        // TODO: Assign the injected UrlRepository to the class field
        this.urlRepository = urlRepository;
    }

    // Method: To Shorten URL
    public String shortenUrl(String originalUrl) {
        // Generating MD5 hash using Spring's DigestUtils
        String fullHash = DigestUtils.md5DigestAsHex(originalUrl.getBytes());
        
        // TODO: Extract the first 6 characters of the hash to create a short code
        String shortCode =fullHash.substring(0,6) ;

        // TODO: Check if shortCode already exists in repository
        if (!urlRepository.exists(shortCode)) {
            // TODO: If no, then save the mapping (shortCode -> originalUrl)
            urlRepository.saveUrl(shortCode,originalUrl);
        }

        // TODO: Return the short code
        return shortCode;
    }

    // Method: To Retrieve Original URL
    public String getOriginalUrl(String shortCode) {
        // TODO: Retrieve the original URL from the repository using the shortCode
        return urlRepository.getOriginalUrl(shortCode);
    }
}


