public class Power {
    public static void main(String[] args) {
        System.out.println("hello, enter a number and its exponent (both must be integers)");
        double x=2;                                              // base
        int k=1000;                                              // exponent
        System.out.println("raising the number: "+x+" to the power of: "+k);
        System.out.println(power(x,k));
    }
    public static double power(double x, int k){             // computes x^k (fast exponentiation)
        boolean negative = false;
        double w = 1;
        if(k<0){                         // for k<0, x^k = 1/(x^-k)
            k*=-1;
            negative = true;
        }
        while(k>0)                 // main loop
        {
            if (k%2 == 1)            // if k is odd, dividing it by 2 rounds it down,
                w *= x;              // so multiply w by x once more

            x*= x;
            k/=2;           // halve k, since x^n = (x^(n/2))^2
        }
        if(negative)
            return 1/w;            // for k<0, x^k = 1/(x^-k)
        return w;
    }
}
