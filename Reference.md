# References
 
1. **ChatGPT Usage**  
   We used ChatGPT throughout the development of this project for:
   - Generating initial code templates for our image processing filters, particularly for structuring functions like `applyBoxBlur`, `applyGaussianBlur`, etc.  
   - Rewriting or reformatting existing functions into different styles (e.g., switching from `std::vector` to raw pointers).  
   - Providing LaTeX and Markdown formatting of documentation sections.  
   - Suggesting optimizations for code readability and maintainability.  
   - [brightness filter](https://chatgpt.com/share/67dbefc0-d1b0-800d-955b-42572693d364) Clarify the project’s objectives, interpret the files structure, understand where to start implementing class and explored techniques for brightness filter. 
   - [histogram filter](https://chatgpt.com/share/67dbf203-0f7c-8004-a981-2397c9ce7583) Explain project’s description, interpret base structure for the filter, and explored techniques for histogram filter. 
   - [gaussian blur and unit tests] Chatgpt was used to help to implement the Gaussian blur filter in 3D, helped to understand the underlying concepts and suggested a separable approach to optimise the convolution process. We also created corresponding unit tests to ensure the filter works (We uploaded images and files so that cannot share the link).
   - [median filter](https://chatgpt.com/share/67dbf203-0f7c-8004-a981-2397c9ce7583) Explain the how 3D median blur works, understand input and output file format, and interpret difference between volume and image object.
   - [combining filters] We used Claude when integrating the filters across 2D and 3D filters. It helped ensure that everything works correctly, confirmed by passing all tests, and that main.cpp properly incorporate these changes. Additionally, I resolved conflicts with some original functions by rewriting parts like the thresholding implementation. ((We uploaded images and files so that cannot share the link).)
 
   All automatically generated code was **thoroughly tested, debugged, and reviewed** to ensure correctness and alignment with project specifications.  
   Any content, including text or code snippets, derived from ChatGPT has been **verified and modified** as necessary to meet the project’s standards and correctness requirements.
 
2. **Module Documentation and Slides**  
   - Davison, T. (2025). *Advanced Programming: Assessment 2 Group Project Briefing* [Slides]. Department of Earth Science & Engineering, Imperial College London.  
     (Referenced as `AdvProg_ProjectBriefing_2025 (1).pdf`)  
   - Davison, T. (2025). *Advanced Programming Group Assignment: Image Filters, Projections and Slices* [Project Brief]. Department of Earth Science & Engineering, Imperial College London.  
     (Referenced as `AdvProg_GroupProject_2025.pdf`)  
 
   These documents provided the **core requirements** for the project, including detailed specifications of image filters, 3D operations, recommended code structure, and evaluation criteria.
 
3. **STB Image Library**  
   - Not an external library per se, but provided in the course repository.  
   - Used for reading and writing images (`stb_image.h` and `stb_image_write.h`).  
   - Documentation available at: [https://github.com/nothings/stb](https://github.com/nothings/stb)  
 
4. **CT Scans Provided**  
   - *Confuciusornis Fossil Scan*  
     \[Data retrieved from\]:  
     [https://doi.org/10.6084/m9.figshare.c.1612235\_D59.v1](https://doi.org/10.6084/m9.figshare.c.1612235_D59.v1)  
   - *Fractured Granite CT Scan*  
     \[Data retrieved from\]:  
     [https://doi.org/10.17612/P7QX1X](https://doi.org/10.17612/P7QX1X)  
 
 
5. **ChatGPT link**
 
    Unfortunately it is not possible to share most of our ChatGPT links since images were used. However, here we provide some of our chat gpt conversations:
 
    - Latex commands and discussing ideas for the report: https://chatgpt.com/share/67dbe839-9790-8005-9d93-e762e55eca2a
    - Apply thresholding debugging: https://chatgpt.com/share/67dbebef-e018-800b-92a9-5bb2d107bfee
    - Generation of unittests for Image class: https://chatgpt.com/share/67dbee6e-efe4-8005-9f09-ea9de7e90b02