# feed-audit

A small C command-line tool for three measurements from the
[Social Listening Playbook](https://www.onegtmlab.dev/growth-playbooks/social-listening).
The playbook's point is that B2B social listening is mostly a filtering problem: the feed is easy to switch on, and the
work is choosing feeds that contain your buyer and qualifying every person before anyone is contacted. This tool does the
counting for the steps that need numbers. C99, no dependencies, builds with `make`.

## 1. Measure who is in a feed before choosing it

Event and topic feeds are often full of sellers, because vendor staff post the most about events. Practitioner creators draw
practitioners and service providers. Before building on a feed, or watching a creator, read who actually posts or comments
and label each author after reading their title: `buyer`, `seller`, `agency` or `other`. Put the labels in a CSV:

```
feed,label
conference-feed,seller
conference-feed,buyer
creator-comments,agency
```

Then count the share per feed:

```bash
make
./feed-audit share examples/sample.csv
./feed-audit share examples/sample.csv --min-buyer 20   # exit 1 if any feed has under 20% buyers
```

The labels are a person's judgment (or the output of a title-grading step); the tool never guesses a label from a title. A
label it does not know is rejected with the row number. Commas inside the feed name are fine; the label is the last field.

## 2. Keep the query broad: measure recall lost by narrowing

The playbook writes the search query for recall and lets the qualification prompt handle precision, because narrowing a query
loses posts you wanted. Count the posts a broad query and a narrower one return over the same period:

```bash
./feed-audit recall 100 60      # 40.0% of recall lost
```

## 3. Expect a large drop: measure yield

Each step from raw feed to qualified person (title grading, company qualification, the check that the person still works
there) removes people. Record the raw count and the qualified count to know the real yield of a feed:

```bash
./feed-audit yield 200 5        # 2.5% of the raw feed qualified
```

The numbers in the examples are made up.

## Test

```bash
make test
```

MIT licensed.
