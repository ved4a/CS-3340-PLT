-- Q1. Quicksort
------------------------------------------------------------
quicksort :: (Ord a) => [a] -> [a]
quicksort [] = []
quicksort (x:xs) =
    let left = quicksort [a | a <- xs, a <= x]
        right  = quicksort [a | a <- xs, a > x]
    in  left ++ [x] ++ right

------------------------------------------------------------
-- Q2. Pascal’s Triangle
------------------------------------------------------------
pascal :: Int -> [[Int]]
pascal n = take n (iterate next [1])
  where
    next row = zipWith (+) ([0] ++ row) (row ++ [0])

------------------------------------------------------------
-- Q3. Pythagorean triples (a,b,c) where a^2 + b^2 = c^2
------------------------------------------------------------
pythagorean :: Int -> [(Int, Int, Int)]
pythagorean n =
    [ (a, b, c) |
        a <- [1..n],
        b <- [a..n],
        c <- [b..n],
        a^2 + b^2 == c^2 ]

------------------------------------------------------------
-- Q4. Pairs that sum to a given target
------------------------------------------------------------
pairsThatSum :: (Eq a, Num a) => a -> [a] -> [(a, a)]
pairsThatSum target xs =
    [ (x, y) |
        (x:rest) <- tails xs,
        y <- rest,
        x + y == target ]
    where
      tails [] = []
      tails l@(_:xs) = l : tails xs

------------------------------------------------------------
-- Q5. Sum of squares of even numbers in a list
------------------------------------------------------------
sumSquareEvens :: [Int] -> Int
sumSquareEvens xs = sum [x^2 | x <- xs, even x]