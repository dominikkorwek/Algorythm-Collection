public class Factorial {
    public static void main(String[] args) {
        System.out.println("hello, enter an integer: ");
        int x=21;
        System.out.println("computing the factorial of: "+x);
        System.out.println(factorial(x));
    }
    public static double factorial(int x){    // computes x!
        double result=1;
        if(x==0)                    // 0! = 1
            return 1;
        for(int i=1;i<=x;i++)   // multiply consecutive numbers
            result*=i;
        return result;
    }
}
