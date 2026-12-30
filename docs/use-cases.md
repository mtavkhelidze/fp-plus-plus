<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 SPDX-License-Identifier: MIT
-->

# Possible Use Cases

> **Draft**

[FP++](../README.md) · [User manual](user-manual.md) ·
[Operations](operations.md)

Suppose you know Scala or Haskell and need to deliver a C++ library,
plug into a native application or run on a device without a JVM.
What would you build with FP++?

These seven examples explore what a mature FP++ could support. The
pipelines are sketches. The [pricing example](#pricing-and-business-rules)
runs with FP++ today. See the [operations reference](operations.md) for
the current API.

## Compilers, interpreters and domain-specific languages

A database accepts a small query language. The compiler must point to
the offending expression when a query fails and emit an execution plan
when it succeeds.

```text
auto compile = tokenize
             | flatMap(parse)
             | flatMap(typeCheck)
             | fmap(optimize)
             | fmap(generate);
```

Represent expressions as an algebraic data type. Pattern matching lets
each compiler pass handle literals, names and function calls separately.
Use `Either` to stop on a syntax error, `Reader` to supply the symbol table
and `State` to assign fresh names during optimisation.

## Data processing engines

A log importer reads compressed files, decodes records and calculates
the number of requests and total bytes served per customer.

```text
auto summarize = decode
               | filter(isBillable)
               | fmap(normalize)
               | groupBy(customer)
               | fmap(foldMap(usage));
```

Fusing grouping and aggregation lets a streaming implementation keep
one running total per customer.
The empty total is zero requests and zero bytes. Combining two totals
adds their respective fields. These operations form a monoid, so workers
can process separate chunks and combine their summaries in any grouping.

## Networking and distributed systems

An API gateway authenticates a request, checks access and calls a service.
The same pattern applies to message brokers and protocol handlers.

```text
auto handle = authenticate
            | flatMap(authorize)
            | flatMap(process)
            | flatMap(respond);
```

If authorisation fails, the gateway must skip the service call. A
Cats Effect-style runtime could use `IO` for the call and `Resource` to
release the connection on completion, failure or cancellation. Structured
concurrency would let a request own the lifetime of its child tasks.

## Pricing and business rules

A checkout service quotes shipping in cents. Orders of at least 50 dollars
ship free. A missing subtotal must reach the caller as an error.

```cpp
#include <fp/fp.h>

#include <cassert>
#include <type_traits>

int main() {
    using namespace fp;

    const auto fee = [](int subtotal) { return subtotal >= 5000 ? 0 : 500; };
    const auto shipping = fmap(fee);

    auto quote = shipping(right<String>(5000));
    auto missing = shipping(left<int>("missing subtotal"));
    static_assert(std::is_same_v<decltype(quote), Either<String, int>>);

    assert(quote.fold(
      [](const String&) { return false; }, [](int cents) { return cents == 0; }
    ));
    assert(missing.fold(
      [](const String& error) { return error == "missing subtotal"; },
      [](int) { return false; }
    ));
}
```

[`fmap` on `Either`](user-manual.md#either) applies the rule only when a
subtotal is available. A larger order service could use `Validated` to
report several independent problems in one response, such as an invalid
quantity and a missing delivery address. The same split between validation
and calculation applies to accounting, tax and risk engines.

## Embedded systems and robotics

A robot reads encoders and a gyroscope to estimate its position.

```text
auto control = readSensors
             | fmap(calibrate)
             | fmap(estimatePosition)
             | fmap(decide)
             | flatMap(actuate);
```

Keeping hardware access at the two ends lets a developer replay recorded
samples through the middle stages on a laptop. On the device, measure
allocations and worst-case latency per control cycle. A fixed-size
`Array` keeps its elements inline, but the enclosing
[storage strategy](dev/storage.md#how-backend-selects-storage) can still
allocate.

## Simulations and game engines

A game server records the commands for each tick. Given a starting world,
the same commands and the same random seed, a deterministic simulation
can replay a disputed match.

```text
auto tick = applyCommands
          | simulatePhysics
          | resolveCollisions
          | updateWorld;
```

Model the transition with `State` and use lenses to update nested records.
Persistent collections could let two simulations branch from the same
world and share unchanged data. For example, prepending a command to an
immutable linked list needs one new node. The old list becomes its tail
and remains available for replay.

## Native libraries for other languages

A Python application calls a C++ library to score a batch of search
results. A Scala service needs the same ranking rules. Both can call
one implementation through small language-specific adapters.

```text
rank :: Vector<Document> -> Either<RankingError, Vector<Score>>
```

The adapter translates the host's input into domain values and converts
the result back to a host collection or error. The ranking code can stay
independent of Python, the JVM and WebAssembly. Measure the cost of moving
a whole batch across the boundary as well as the time spent scoring it.

[README](../README.md) · [Value system](value-system.md) · [Storage](dev/storage.md)
