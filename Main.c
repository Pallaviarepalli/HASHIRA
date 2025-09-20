import org.json.JSONObject;
import java.io.*;
import java.math.BigInteger;
import java.nio.file.Files;
import java.nio.file.Paths;
import java.util.*;

public class Main {

    // Optional: Define a modulus if working in a finite field
    static final BigInteger MOD = null; // Set to a prime like new BigInteger("208351617316091241234326746312124448251235562226470491514186331217050270460481");

    public static void main(String[] args) throws Exception {
        String[] files = {"testcase1.json", "testcase2.json"};

        for (String file : files) {
            try {
                JSONObject json = new JSONObject(Files.readString(Paths.get(file)));

                JSONObject keys = json.getJSONObject("keys");
                int n = keys.getInt("n");
                int k = keys.getInt("k");

                List<Point> points = new ArrayList<>();
                for (String key : json.keySet()) {
                    if (key.matches("\\d+")) {
                        JSONObject obj = json.getJSONObject(key);
                        int x = Integer.parseInt(key);
                        String baseStr = obj.getString("base");
                        String valStr = obj.getString("value");

                        int base = Integer.parseInt(baseStr);
                        BigInteger y = new BigInteger(valStr, base);
                        points.add(new Point(BigInteger.valueOf(x), y));
                    }
                }

                if (k > points.size()) {
                    throw new IllegalArgumentException("Not enough points to reconstruct the secret");
                }

                points.sort(Comparator.comparing(p -> p.x));
                List<Point> subset = points.subList(0, k);

                BigInteger secret = lagrangeConstant(subset);
                System.out.println("Secret for " + file + " = " + secret);
            } catch (Exception e) {
                System.err.println("Error processing file " + file + ": " + e.getMessage());
            }
        }
    }

    private static BigInteger lagrangeConstant(List<Point> pts) {
        BigInteger result = BigInteger.ZERO;

        for (int i = 0; i < pts.size(); i++) {
            BigInteger xi = pts.get(i).x;
            BigInteger yi = pts.get(i).y;
            BigInteger numerator = BigInteger.ONE;
            BigInteger denominator = BigInteger.ONE;

            for (int j = 0; j < pts.size(); j++) {
                if (j == i) continue;
                BigInteger xj = pts.get(j).x;
                numerator = numerator.multiply(xj.negate());
                denominator = denominator.multiply(xi.subtract(xj));
            }

            BigInteger term;
            if (MOD != null) {
                term = yi.multiply(numerator).multiply(denominator.modInverse(MOD)).mod(MOD);
            } else {
                term = yi.multiply(numerator).divide(denominator);
            }

            result = (MOD != null) ? result.add(term).mod(MOD) : result.add(term);
        }

        return result;
    }

    private static class Point {
        BigInteger x, y;
        Point(BigInteger x, BigInteger y) {
            this.x = x;
            this.y = y;
        }
    }
}
