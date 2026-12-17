#include<stdio.h>
#include<math.h>

double division(double, double);
double modulus(int, int);
void print_menu();

int main(){
    int choice;
    double first, second, result=0;
    while(1){
        print_menu();
        scanf("%d", &choice);
        if(choice == 7){
            break;
        }
        if(choice <1 || choice >7){
            fprintf(stderr, "Invalid Menu choice");
            continue;
        }
        printf("Enter first number:");
        scanf("%lf", &first);
        printf("Enter second number:");
        scanf("%lf", &second);
        
        switch(choice){
            case 1: //Addition
            result = first + second;
            break;
            case 2://Subtraction
            result = first - second;
            break;
            case 3://Multipication
            result = first * second;
            break;
            case 4://division
            result = division(first, second);
            break;
            case 5://Modulus
            result = modulus(first, second);
            break;
            case 6://Power
            result = pow(first, second);
            break;
            default:
            break;
            
        }
        if(!isnan(result)){
            printf("\nResult of operation is: %.2f",result);
        }
        
    };
    return 0;
}
double division(double a, double b){
    if(b == 0){
        fprintf(stderr, "Invalid argument for division");
        return NAN;
    }else{
        return a/b;
    }
}

double modulus(int a, int b){
    if(b == 0){
        fprintf(stderr, "Invalid argument for modulus");
        return NAN;
    }else{
        return a%b;
    }
}

void print_menu(){
    printf("\n------------------------------\n");
    printf("Welcome to 2 simple calculator\n");
    printf("1.Addition\n");
    printf("2.Subtraction\n");
    printf("3.Multipication\n");
    printf("4.divisionion\n");
    printf("5.Modulus\n");
    printf("6.Power\n");
    printf("7.Exit\n");
    printf("Enter your choice:");
}   
    
    
