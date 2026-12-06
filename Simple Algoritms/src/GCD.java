import java.util.Scanner;

public class GCD {
    public static void main(String[] args) {

        // read two numbers
        Scanner scanner = new Scanner(System.in);
        int n = scanner.nextInt();
        int m = scanner.nextInt();
        int tmp;
        System.out.print("GCD of " + n + " and " + m + " is ");

        // Euclidean algorithm
        while (m != 0) {
            tmp = m;
            m = n % m;
            n = tmp;
        }
        if(n<0)
            n*=-1;
        System.out.println(n);

    }
}
