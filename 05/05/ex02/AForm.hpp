#ifndef AFORM_HPP
#define AFORM_HPP

#include <string>
#include <exception>
#include <iostream>

class Bureaucrat;

class AForm
{
    public:
        AForm();
        AForm(const AForm &other);
        AForm &operator=(const AForm &other);
        virtual ~AForm();

        AForm(const std::string& _name,int s_grade,int e_grade);

        const std::string &getName() const;
        int get_Sgrade() const;
        int get_Egrade() const;
        bool getIsSigned() const;

        void beSigned(const Bureaucrat& bureaucrat);
        void execute(Bureaucrat const &executor) const;

        class GradeTooHighException : public std::exception
        {
        public:
            virtual const char *what() const throw();
        };
        class GradeTooLowException : public std::exception
        {
        public:
            virtual const char *what() const throw();
        };
        class FormNotSignedException : public std::exception
        {
        public:
            virtual const char *what() const throw();
        };

    protected:
        virtual void action() const = 0;

    private:
        const std::string _name;
        bool is_signed;
        const int s_grade;
        const int e_grade;
};

std::ostream &operator<<(std::ostream &out,
                         const AForm &form);

#endif
