#pragma once

#include <string>
#include <vector>

namespace CBLT {
    class Macro {
        private:
            std::vector<std::string> directives;  /* Directives to execute */
        public:
            // Constructor
            Macro(void);

            // Destructor
            ~Macro(void);
        
            // Get the directives vector
            std::vector<std::string> Directives(void);

            //
            // NOTE:
            //
            // Macro files will be like this:
            // 
            // a.macrocblt -> called by :@a
            //
            // and it will contain stuff like
            // 
            // :w
            // :q
            //
            // Executed in this particular order
            //
            // if we want to use an argument ->
            //
            //  bad_msg.macrocblt -> called by :@bad_msg with arguments :@bad_msg 404 Bad req
            //
            //  <inside bad_msg.macrocblt> 
            //
            //  ! marg1 = 404
            //  ! marg2 = Bad
            //  ! marg3 = req
            //  :msg @marg1 @marg2 @marg3 Called by bad_msg macro
            //   
            //  else we can use it like this
            //  :msg @margs
            //   
            //  which places all arguments in order.
            //
            //  If we want all arguments after a specific one we can do this
            //  
            //  ! All arguments after argument 1 (exclusive)
            //  :msg @margs1 
            //
            //  ! All arguments after argument 5
            //  :msg @margs5
            //
    }; // Macro class
} // CBLT